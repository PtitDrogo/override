int main(int argc, char **argv, char **envp)
{
    int      ret;
    int      canary;
    char     cmd[20];
    int      storage[100];

    /* Stack canary (GS-based, as in the original) */
    canary = *(int *)(__builtin_ia32_rdgsbase32() + 0x14);
    memset(storage, 0, sizeof(storage));
    for (char **p = argv; *p != NULL; p++)
        memset(*p, 0, strlen(*p));

    /* Zero out envp strings */
    for (char **p = envp; *p != NULL; p++)
        memset(*p, 0, strlen(*p));

    puts(
        "----------------------------------------------------\n"
        "  Welcome to wil's crappy number storage service!  \n"
        "..."
        "   wil has reserved some storage :>                 \n"
        "----------------------------------------------------\n"
    );

    while (1) {
        printf("Input command: ");

        ret = 1;
        memset(cmd, 0, sizeof(cmd));
        fgets(cmd, 20, stdin);
        size_t len = strlen(cmd);
        if (len > 0 && cmd[len - 1] == '\n')
            cmd[len - 1] = '\0';

        if (strncmp(cmd, "store", 5) == 0) {
            ret = store_number(storage);
        }
        else if (strncmp(cmd, "read", 4) == 0) {
            ret = read_number(storage);
        }
        else if (strncmp(cmd, "quit", 4) == 0) {
            if (canary == *(int *)(__builtin_ia32_rdgsbase32() + 0x14))
                return 0;
            __stack_chk_fail(); 
        }

        if (ret == 0)
            printf(" Completed %s command successfully\n", cmd);
        else
            printf(" Failed to do %s command\n", cmd);
    }
}


int store_number(int *storage) //This is an int !
{
    printf(" Number: ");
    unsigned int value = get_unum();

    printf(" Index: ");
    unsigned int index = get_unum();

    if ((index % 3 == 0) || (value >> 24 == 0xb7)) {
        puts(" *** ERROR! ***");
        puts("   This index is reserved for wil!");
        puts(" *** ERROR! ***");
        return 1;
    }

    storage[index] = value; //Using the uint here for int pointer dereference.
    return 0;
}

int read_number(int *storage)
{
    printf(" Index: ");
    unsigned int index = get_unum();

    printf(" Number at data[%u] is %u\n", index, storage[index]);
    return 0;
}

unsigned int get_unum(void)
{
    unsigned int value = 0;
    fflush(stdout);
    scanf("%u", &value);
    clear_stdin();
    return value;
}