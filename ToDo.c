#include <stdio.h>
#include <string.h>

void append_task(const char *task) {
    FILE *fp = fopen("todo.txt", "a");
    if (!fp) {
        printf("Can't open todo.txt\n");
        return;
    }
    fprintf(fp, "%s\n", task);
    fclose(fp);
    printf("Task added.\n");
}

void list_tasks() {
    FILE *fp = fopen("todo.txt", "r");
    if (!fp) {
        printf("No tasks yet.\n");
        return;
    }
    char line[256];
    while (fgets(line, sizeof(line), fp)) {
        printf("%s", line);
    }
    fclose(fp);
}

int main() {
    char in[128];
    printf("Simple To-Do (a:add, l:list, q:quit)\n");

    while (1) {
        printf("> ");
        if (!fgets(in, sizeof(in), stdin)) break;

        // remove newline
        in[strcspn(in, "\n")] = 0;

        if (in[0] == 'a') {
            printf("Enter task: ");
            if (fgets(in, sizeof(in), stdin)) {
                in[strcspn(in, "\n")] = 0;
                append_task(in);
            }
        } else if (in[0] == 'l') {
            list_tasks();
        } else if (in[0] == 'q') {
            printf("Bye.\n");
            return 0;
        } else {
            printf("Unknown command\n");
        }
    }

    return 0;
}
