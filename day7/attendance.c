#include <ctype.h>
#include <errno.h>
#include <stdio.h>
#include <string.h>

#define FILE_NAME "attendance.txt"
#define LINE_SIZE 256

typedef struct {
    char date[11], id[21], name[61];
    char status;
} Record;

/* Return 0 on end of input, 1 for a line, -1 for overlong input. */
static int read_line(const char *prompt, char *buf, size_t size) {
    int ch;
    printf("%s", prompt);
    fflush(stdout);
    if (!fgets(buf, (int)size, stdin)) return 0;
    if (strchr(buf, '\n')) {
        buf[strcspn(buf, "\r\n")] = '\0';
        return 1;
    }
    ch = getchar();
    if (ch == '\n' || ch == EOF) return 1;
    while ((ch = getchar()) != '\n' && ch != EOF) {}
    puts("Input too long. Try again.");
    return -1;
}

static int ask(const char *prompt, char *buf, size_t size) {
    int result;
    do { result = read_line(prompt, buf, size); } while (result < 0);
    return result;
}

static int valid_id(const char *id) {
    size_t i;
    if (!*id) return 0;
    for (i = 0; id[i]; ++i)
        if (!isdigit((unsigned char)id[i])) return 0;
    return 1;
}

static int valid_date(const char *s) {
    int year, month, day, days;
    size_t i;
    static const int lengths[] = {31,28,31,30,31,30,31,31,30,31,30,31};
    if (strlen(s) != 10 || s[4] != '-' || s[7] != '-') return 0;
    for (i = 0; i < 10; ++i)
        if (i != 4 && i != 7 && !isdigit((unsigned char)s[i])) return 0;
    year = (s[0]-'0')*1000 + (s[1]-'0')*100 + (s[2]-'0')*10 + s[3]-'0';
    month = (s[5]-'0')*10 + s[6]-'0';
    day = (s[8]-'0')*10 + s[9]-'0';
    if (year < 1 || month < 1 || month > 12) return 0;
    days = lengths[month-1];
    if (month == 2 && year%4 == 0 && (year%100 != 0 || year%400 == 0)) ++days;
    return day >= 1 && day <= days;
}

static int parse_record(const char *line, Record *r) {
    return sscanf(line, "%10[^|]|%20[^|]|%60[^|]|%c",
                  r->date, r->id, r->name, &r->status) == 4
           && valid_date(r->date) && valid_id(r->id)
           && (r->status == 'P' || r->status == 'A');
}

/* 1 = duplicate, 0 = not found, -1 = read error. */
static int already_recorded(const Record *r) {
    FILE *file = fopen(FILE_NAME, "r");
    char line[LINE_SIZE];
    Record current;
    if (!file) return errno == ENOENT ? 0 : -1;
    while (fgets(line, sizeof line, file)) {
        if (parse_record(line, &current) && !strcmp(current.date, r->date)
            && !strcmp(current.id, r->id)) {
            fclose(file);
            return 1;
        }
    }
    if (ferror(file)) { fclose(file); return -1; }
    fclose(file);
    return 0;
}

static void add_record(void) {
    Record r;
    char status[16];
    FILE *file;
    int found, result, closed;
    if (!ask("Date (YYYY-MM-DD): ", r.date, sizeof r.date)) return;
    if (!valid_date(r.date)) { puts("Invalid date."); return; }
    if (!ask("Student ID: ", r.id, sizeof r.id)) return;
    if (!valid_id(r.id)) { puts("ID must contain digits only."); return; }
    if (!ask("Student name: ", r.name, sizeof r.name)) return;
    if (!*r.name || strchr(r.name, '|')) { puts("Invalid name."); return; }
    if (!ask("Status (P/A): ", status, sizeof status)) return;
    r.status = (char)toupper((unsigned char)status[0]);
    if (strlen(status) != 1 || (r.status != 'P' && r.status != 'A')) {
        puts("Enter P or A."); return;
    }
    found = already_recorded(&r);
    if (found < 0) { puts("Could not read the attendance file."); return; }
    if (found) { puts("This student already has a record for that date."); return; }
    file = fopen(FILE_NAME, "a");
    if (!file) { perror("Cannot open attendance file"); return; }
    result = fprintf(file, "%s|%s|%s|%c\n", r.date, r.id, r.name, r.status);
    closed = fclose(file);
    if (result < 0 || closed != 0) { puts("Could not save the record."); return; }
    puts("Attendance saved.");
}

static void show_records(int summary) {
    char date[11], line[LINE_SIZE];
    Record r;
    int present = 0, absent = 0;
    FILE *file;
    if (summary) {
        if (!ask("Date (YYYY-MM-DD): ", date, sizeof date)) return;
        if (!valid_date(date)) { puts("Invalid date."); return; }
    }
    file = fopen(FILE_NAME, "r");
    if (!file) {
        if (errno == ENOENT) puts("No records yet.");
        else perror("Cannot open attendance file");
        return;
    }
    if (!summary) puts("Date       | ID | Name | Status");
    while (fgets(line, sizeof line, file)) {
        if (!parse_record(line, &r)) continue;
        if (summary && strcmp(date, r.date)) continue;
        if (r.status == 'P') ++present; else ++absent;
        if (!summary)
            printf("%s | %s | %s | %s\n", r.date, r.id, r.name,
                   r.status == 'P' ? "Present" : "Absent");
    }
    if (ferror(file)) puts("Error reading attendance file.");
    fclose(file);
    if (summary) printf("Present: %d\nAbsent: %d\n", present, absent);
    else if (!present && !absent) puts("No valid records found.");
}

int main(void) {
    char choice[16];
    for (;;) {
        puts("\nStudent Attendance Tracker");
        puts("1. Record attendance\n2. View records\n3. Date summary\n4. Exit");
        if (!ask("Choose: ", choice, sizeof choice)) break;
        if (!strcmp(choice, "1")) add_record();
        else if (!strcmp(choice, "2")) show_records(0);
        else if (!strcmp(choice, "3")) show_records(1);
        else if (!strcmp(choice, "4")) break;
        else puts("Choose 1, 2, 3 or 4.");
    }
    return 0;
}
