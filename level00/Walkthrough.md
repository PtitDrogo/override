# Level00 - Walkthrough

## Analyse du code

```c
if (local_14[0] != 0x149c) {
    puts("\nInvalid Password!");
} else {
    puts("\nAuthenticated!");
    system("/bin/sh");
}
```

**Condition** : `local_14[0]` doit égaler `0x149c` pour accéder au shell.

---

## Conversion hex → décimal

```
0x149c = 5276 (décimal)
```

---

## Solution

```bash
./level00
# Password: 5276
# Authenticated!
# $
```

Ou en piping :
```bash
echo "5276" | ./level00
```