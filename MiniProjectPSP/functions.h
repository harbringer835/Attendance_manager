#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#define MAX_STUD 30
#define WORKING_DAYS 20
#define NAME_LEN 20

typedef struct student {
    int Roll_no;
    char name[NAME_LEN];
    int days_present;
    int days_absent;
} Stud;

void clear_input(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

int read_int(const char *prompt) {
    int value;
    while (1) {
        printf("%s", prompt);
        int r = scanf("%d", &value);
        if (r == 1) {
            clear_input();
            return value;
        }
        if (r == EOF) {
            printf("\nInput closed. Exiting.\n");
            exit(1);
        }
        printf("Invalid input! Please enter a number.\n");
        clear_input();
    }
}

int valid_days(int present, int absent) {
    if (present < 0 || absent < 0) {
        printf("Days cannot be negative.\n");
        return 0;
    }
    if (present + absent > WORKING_DAYS) {
        printf("Present + Absent cannot exceed %d working days.\n", WORKING_DAYS);
        return 0;
    }
    return 1;
}

int file_exists_in_dir(const char *dir, const char *filename) {
    char path[1024];
    int written = snprintf(path, sizeof(path), "%s/%s", dir, filename);
    if (written < 0 || (size_t)written >= sizeof(path)) {
        return 0;
    }
    struct stat buffer;
    return (stat(path, &buffer) == 0);
}

void change_Student_Record(const char *path, int Target_roll, const char *name,
                           int days_present, int days_absent) {
    char temp_path[1100];
    snprintf(temp_path, sizeof(temp_path), "%s.tmp", path);
    FILE *file = fopen(path, "r");
    FILE *temp = fopen(temp_path, "w");
    if (file == NULL || temp == NULL) {
        printf("Error Opening File..\n");
        if (file) fclose(file);
        if (temp) fclose(temp);
        return;
    }
    char buffer[1024];
    int found = 0;
    if (fgets(buffer, sizeof(buffer), file) != NULL) {
        fputs(buffer, temp);
    }
    int s_nos;
    int roll_no;
    char names[50];
    int d_pre;
    int d_abs;
    int total;
    while (fgets(buffer, sizeof(buffer), file) != NULL) {
        if (sscanf(buffer, "%d,%d,%49[^,],%d,%d,%d",
                   &s_nos, &roll_no, names, &d_pre, &d_abs, &total) == 6) {
            if (roll_no == Target_roll) {
                int new_total = days_present + days_absent;
                fprintf(temp, "%d,%d,%s,%d,%d,%d\n",
                        s_nos, Target_roll, name, days_present, days_absent, new_total);
                found = 1;
            } else {

                fprintf(temp, "%d,%d,%s,%d,%d,%d\n",
                        s_nos, roll_no, names, d_pre, d_abs, d_pre + d_abs);
            }
        } else {
            fputs(buffer, temp);
        }
    }
    fclose(file);
    fclose(temp);
    if (found) {
        remove(path);
        rename(temp_path, path);
        printf("Student record updated successfully!\n");
    } else {
        remove(temp_path);
        printf("Target roll number %d not found.\n", Target_roll);
    }
}

#endif
