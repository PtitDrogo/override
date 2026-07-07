int main(void)
{
    int password;
    
    srand(time(NULL));  // seed RNG with current time
    
    puts("***********************************");
    puts("*\t\tlevel03\t\t**");
    puts("***********************************");
    
    printf("Password: ");
    scanf("%d", &password);
    
    test(password, 322424845);
    return 0;
}

void test(int user_input, int random_value)
{
    int diff = random_value - user_input;

    switch (diff) {
        case 1:  decrypt(1);  break;
        case 2:  decrypt(2);  break;
        case 3:  decrypt(3);  break;
        // ...
        case 21: decrypt(21); break;
        default: decrypt(rand()); break; 
    }
}

int decrypt(int key)
{
    char encoded[] = {
        0x51, 0x7d, 0x7c, 0x75, 0x60, 0x73, 0x66,
        0x67, 0x7e, 0x73, 0x66, 0x7b, 0x7d, 0x7c,
        0x61, 0x33, 0x00
    };

    int len = strlen(encoded);
    for (int i = 0; i < len; i++) {
        encoded[i] ^= (byte)key;
    }

    if (strcmp(encoded, "Congratulations!") == 0) {
        return system("/bin/sh");
    } else {
        return puts("\nInvalid Password");
    }
}