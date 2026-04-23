#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define GPIO_DEBUG "/sys/kernel/debug/gpio"
#define CHECK_INTERVAL_US 500000  // 0.5 秒

int is_acc_off(void) {
    FILE *fp = fopen(GPIO_DEBUG, "r");
    if (!fp) return 0;

    char line[256];
    int acc_off = 0;
    while (fgets(line, sizeof(line), fp)) {
        if (strstr(line, "gpio-133")) {
            if (strstr(line, "in  hi")) acc_off = 1;
            break;
        }
    }
    fclose(fp);
    return acc_off;
}

int main(void) {
    printf("ACC monitor started (debugfs polling)\n");
    system("logger -t ACC_MONITOR \"ACC monitor started\"");

    while (1) {
        if (is_acc_off()) {
            printf("ACC OFF, system sleeping...\n");
            system("logger -t ACC_MONITOR \"ACC OFF, going to sleep\"");
            system("sync");
            system("echo mem > /sys/power/state");
            printf("Woke up, continue monitoring\n");
            system("logger -t ACC_MONITOR \"Woke up, continue monitoring\"");
        }
        usleep(CHECK_INTERVAL_US);
    }
    return 0;
}