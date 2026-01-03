#include <stdio.h>

#define MAX_TASKS 100
#define MAX_TEXT 100
#define FILE_NAME "tasks.txt"

typedef struct {
    char text[MAX_TEXT];
    int done; // 0 - не выполнена, 1 - выполнена
} Task;


int main() {
    Task tasks[MAX_TASKS];
    int task_count = 0;
    int choice = 0;

    /* ====== ЗАГРУЗКА ИЗ ФАЙЛА ====== */
    FILE *file = fopen(FILE_NAME, "r");
    if (file != NULL) {
        while (task_count < MAX_TASKS &&
            fscanf(file, "%d|%99[^\n]\n",
                &tasks[task_count].done,
                tasks[task_count].text) == 2) {
            task_count++;
        }
        fclose(file);
    }
    /* ===== МЕНЮ ====== */
    while (choice != 5) {
        printf("\nTODO LIST\n");
        printf("1. Показать задачи\n");
        printf("2. Добавить задачу\n");
        printf("3. Отметить выполненной\n");
        printf("4. Удалить задачу\n");
        printf("5. Выход\n");
        printf("Выбор: ");

        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (task_count == 0) {
                    printf("Список задач пуст\n");
                } else {
                    for (int i = 0; i < task_count; i++) {
                        printf("%d) [%c] %s\n",
                            i + 1,
                            tasks[i].done ? 'x' : ' ',
                            tasks[i].text);


                    }
                }
                break;
            case 2:
                if (task_count >= MAX_TASKS) {
                    printf("Список задач переполнен\n");
                    break;
                }

                printf("Введите текст задачи: ");
                getchar(); //убрать \n после scanf
                fgets(tasks[task_count].text, MAX_TEXT, stdin);

                tasks[task_count].done = 0;
                task_count++;

                printf("Задача выполнена\n");
                break;
            case 3: {
                int num;
                if (task_count == 0) {
                    printf("Нет задач\n");
                    break;
                }

                printf("Введите номер задачи: ");
                scanf("%d", &num);

                if (num < 1 || num > task_count) {
                    printf("Неверный номер\n");
                } else {
                    tasks[num - 1].done = 1;
                    printf("Задача отмечена как выполненная\n");
                }
                break;
            }

            case 4: {
                int num;
                if (task_count == 0) {
                    printf("Нет задач для удаления\n");
                    break;
                }

                printf("Введите номер задачи: ");
                scanf("%d", &num);

                if (num < 1 || num > task_count) {
                    printf("Неверный номер\n");
                    break;
                }

                for (int i = num -1; i < task_count - 1; i++) {
                    tasks[i] = tasks[i + 1];
                }

                task_count--;
                printf("Задача удалена\n");
                break;
            }
            case 5:
                printf("Сохранение и выход...\n");
                break;

            default:
                printf("Неверный выбор\n");
        }
    }
    /* ===== СОХРАНЕНИЕ В ФАЙЛ ===== */
    file = fopen(FILE_NAME, "w");
    if (file != NULL) {
        for (int i = 0; i < task_count; i++) {
            fprintf(file, "%d|%s\n",
                tasks[i].done,
                tasks[i].text);
        }
        fclose(file);
    } else {
        printf("Ошибка сохранения файла");
    }

        return 0;
    }