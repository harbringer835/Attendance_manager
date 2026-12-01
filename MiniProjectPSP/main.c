#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <sys/stat.h>
#include <ctype.h>
#include "functions.h"



int main(void) {
    const char *dir = ".";
    const char *filename = "data.csv";
    char filepath[1100];
    snprintf(filepath, sizeof(filepath), "%s/%s", dir, filename);

    while (1) {
        if (file_exists_in_dir(dir, filename)) {
            printf("Your file is being Opened\n");

            int choice_f = 0;
            printf("**************************************\n");
            printf("1 - Access / Print the data to console\n");
            printf("2 - change the data\n");
            printf("3 - Exiting the program\n");
            while (1) {
                choice_f = read_int("Enter your CHOICE > ");
                printf("**************************************\n");
                if (choice_f < 1 || choice_f > 3) {
                    printf("Invalid Choice\n");
                    printf("Enter a Valid Choice!\n");
                    continue;
                }
                break;
            }
            if (choice_f == 1) {
                FILE *file2 = fopen(filepath, "r");
                if (file2 == NULL) {
                    printf("Error Opening the File !!\n");
                    return 1;
                }
                char buffer[256];
                if (fgets(buffer, sizeof(buffer), file2) == NULL) {
                    printf("The file is empty closing the file...\n");
                    fclose(file2);
                    return 0;
                }
                int s_no = 0;
                int roll_no = 0;
                char names[50];
                int days_p = 0;
                int days_a = 0;
                int total = 0;
                printf("S.No\tRoll\tName                Present\tAbsent\t\tTotal\n");
                while (fgets(buffer, sizeof(buffer), file2) != NULL) {
                    if (sscanf(buffer, "%d,%d,%49[^,],%d,%d,%d",
                               &s_no, &roll_no, names, &days_p, &days_a, &total) == 6) {
                        printf("%d\t%d\t", s_no, roll_no);
                        int name_length = (int)strlen(names);
                        printf("%s", names);
                        for (int j = 0; j < (20 - name_length); j++) {
                            printf(" ");
                        }

                        printf("%d\t\t%d\t\t%d\n", days_p, days_a, days_p + days_a);
                    }
                }
                fclose(file2);
            }
            else if (choice_f == 2) {
                printf("What do you want to change: \n");
                printf("1 - Name\n");
                printf("2 - Days Present\n");
                printf("3 - Days Absent\n");
                int choice3 = 0;
                while (1) {
                    choice3 = read_int("Enter Your Choice > ");
                    if (choice3 > 3 || choice3 < 1) {
                        printf("Invalid Choice!!\n");
                        continue;
                    }
                    break;
                }

                int target_roll_no = read_int("Enter Your target Roll Number: ");

                FILE *file3 = fopen(filepath, "r");
                if (file3 == NULL) {
                    printf("Error Opening the File !!\n");
                    printf("Closing the Application!!\n");
                    return 1;
                }
                char buffer[512];
                int s_no = 0;
                int roll_no = 0;
                char names[50] = "";
                int days_p = 0;
                int days_a = 0;
                int total = 0;
                int found = 0;
                if (fgets(buffer, sizeof(buffer), file3) != NULL) {
                    while (fgets(buffer, sizeof(buffer), file3) != NULL) {
                        if (sscanf(buffer, "%d,%d,%49[^,],%d,%d,%d",
                                   &s_no, &roll_no, names, &days_p, &days_a, &total) == 6
                            && roll_no == target_roll_no) {
                            found = 1;
                            break;
                        }
                    }
                }
                fclose(file3);
                if (!found) {
                    printf("Target roll number %d not found.\n", target_roll_no);
                    continue;
                }
                switch (choice3) {
                    case 1: {
                        char New_name[NAME_LEN];
                        printf("Enter Your New Name: \n");
                        if (scanf("%19s", New_name) != 1) {
                            printf("Invalid name.\n");
                            clear_input();
                            break;
                        }
                        clear_input();
                        change_Student_Record(filepath, target_roll_no, New_name, days_p, days_a);
                        break;
                    }
                    case 2: {
                        int New_dp = read_int("Enter the new days present: ");
                        if (valid_days(New_dp, days_a))
                            change_Student_Record(filepath, target_roll_no, names, New_dp, days_a);
                        break;
                    }
                    case 3: {
                        int New_da = read_int("Enter the new days absent: ");
                        if (valid_days(days_p, New_da))
                            change_Student_Record(filepath, target_roll_no, names, days_p, New_da);
                        break;
                    }
                }
            }
            else if (choice_f == 3) {
                printf("Exiting the Program\n");
                printf("----------- Thanks For Using :)----------\n");
                break;
            }
        }
        else {
            printf("There is no data student record that is available in this device\n");
            printf("Do you want to create a new such file ? (Y)es / (N)o : ");
            char choice = '\0';
            if (scanf(" %c", &choice) != 1) {
                printf("\nInput closed. Exiting.\n");
                return 1;
            }
            clear_input();
            choice = (char)tolower((unsigned char)choice);
            if (choice == 'y') {
                int no_stud = 0;
                while (1) {
                    no_stud = read_int("How many number of students are there: ");
                    if (no_stud <= 0 || no_stud > MAX_STUD) {
                        printf("Invalid number of students\n");
                        printf("Please enter a valid number!!\n");
                        continue;
                    }
                    break;
                }
                Stud Students[MAX_STUD];
                printf("---------------Data Entering Format-------------\n");
                printf("Roll_No\tname\tDays_Present\tDays_absent\n");
                printf("--> Each value should be separated by a tab or space\n");
                for (int i = 0; i < no_stud; ++i) {
                    while (1) {
                        int r = scanf("%d %19s %d %d",
                                      &Students[i].Roll_no,
                                      Students[i].name,
                                      &Students[i].days_present,
                                      &Students[i].days_absent);
                        if (r == EOF) {
                            printf("\nInput closed. Exiting.\n");
                            return 1;
                        }
                        if (r == 4) {
                            int dup = 0;
                            for (int k = 0; k < i; ++k) {
                                if (Students[k].Roll_no == Students[i].Roll_no) dup = 1;
                            }
                            if (dup) {
                                printf("Roll number already used, please re-enter this student's data:\n");
                            } else if (valid_days(Students[i].days_present, Students[i].days_absent)) {
                                break;
                            } else {
                                printf("Please re-enter this student's data:\n");
                            }
                        } else {
                            printf("Invalid entry, please re-enter this student's data:\n");
                        }
                        clear_input();
                    }
                }
                clear_input();

                FILE *file = fopen(filepath, "w");
                if (file == NULL) {
                    printf("Error Could not Open the file!!\n");
                    printf("Exiting the file.");
                    return 1;
                }
                fprintf(file, "S.No,Roll_no,Name,Days_Present,Days_absent,Total_Working_Days\n");
                for (int i = 0; i < no_stud; ++i) {

                    fprintf(file, "%d,%d,%s,%d,%d,%d\n",
                            i + 1,
                            Students[i].Roll_no,
                            Students[i].name,
                            Students[i].days_present,
                            Students[i].days_absent,
                            Students[i].days_present + Students[i].days_absent);
                }
                fclose(file);
                printf("Your file is created!!\n");
                continue;
            }
            else if (choice == 'n') {
                printf("Thanks for using our Program!\n");
                printf("Exiting the PROGRAM!\n");
                return 0;
            }
            else {
                printf("Please enter Y or N.\n");
            }
        }
    }
    return 0;
}
