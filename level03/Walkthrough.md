### PassWord found

```bash
./level03 
***********************************
*		level03		**
***********************************
Password:322424827
$ hell
/bin/sh: 1: hell: not found
$ ^C
$ 
level03@OverRide:~$ ./level03 
***********************************
*		level03		**
***********************************
Password:322424827
$ echo hello world
hello world
```

Voila merci d'etre venu a mon walkthrough


Bon on petite explication est de rigueur avant de commencer a dire qu'il faut connaitre le mot de passe

Le mieux est de commencer par la fin et de revenir au debut

```c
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
```

Nous avons une fonction decrypt qui va simplement xor tout les elements de sa liste encoded avec la valeur passer en argument.
Ensuite, si le resultat de cette operation est Congratulations, cela ouvre un shell.
Un passage rapide sur un site de cryptage nous permet de voir le resultat rapidement.

![alt text](image.png)

Il faut donc que key soit egal a 18.

## RAndom, or is it

```c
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
```

Il y a une fonction test qui va faire la difference entre l'user input et une valeur "random".

Nous voulons que le resultat de ca tombe sur 18.

```c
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
```

En regardant le main, vous pouvez voir que j'ai ecris une valeur fixe.

Il se trouve que notre premiere interpretation du code ici pensait que le programme appelait rand(), et apres beaucoup d'echecs de manipulation de l'aleatoire, nous sommes repasser sur un comparateur de decompilateur.

![alt text](image-1.png)

Il se trouve que cela n'est pas si random que ca, et que puisque 322424845 est tj passer en argument, il faut passer 322424845 - 18, soit 
```
322424827
```

Ce qui du coup nous ouvre un shell !

Flag:
```
kgv3tkEb9h2mLkRsPkXRfc2mHbjMxQzvb2FrgKkf
```


