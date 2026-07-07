void main(void)
{
    char buf[100];
    unsigned int i = 0;

    fgets(buf, 100, stdin);

    while (1) {
        if (i >= strlen(buf)) {
            printf(buf);   // format string vulnerability
            exit(0);
        }

        // si caractère majuscule (A-Z), le passer en minuscule
        if (buf[i] > '@' && buf[i] < '[') {
            buf[i] = buf[i] ^ 0x20;
        }

        i++;
    }
}