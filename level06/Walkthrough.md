# Level06 - Serial Generation Algorithm

## Fonctionnement de l'algorithme

Le programme utilise **dérivation de serial depuis login** (pas de "tri", mais de génération).

### Étapes du code C :

```c
// 1. Seed initial avec le 4ème caractère (index 3)
expected_serial = (login[3] ^ 0x1337) + 0x5eeded;

// 2. Pour chaque caractère du login
for (i = 0; i < len; i++) {
    expected_serial += (login[i] ^ expected_serial) % 0x539;
}

// 3. Comparer serial entré == expected_serial
return (serial == expected_serial) ? 0 : 1;
```

### Logic breakdown :

| Étape | Opération | Exemple (login[3]='d'=0x64) |
|-------|-----------|-----|
| **Seed** | `(login[3] ^ 0x1337) + 0x5eeded` | `(0x64 ^ 0x1337) + 0x5eeded = 0x5eebf9` |
| **Boucle** | `expected_serial += (char ^ expected_serial) % 0x539` | Accumule XOR + modulo pour chaque char |
| **Résultat** | Serial final | Unique par login |

---

## Inversion : Générer le serial depuis le login

```python
def generate_serial(login):
    if len(login) < 6:
        return None

    # Seed initial (4ème caractère)
    expected_serial = ((ord(login[3]) ^ 0x1337) + 0x5eeded) & 0xffffffff

    # Accumulation (chaque caractère)
    for char in login:
        if ord(char) < 32:  # Control characters forbidden
            return None
        
        xor_val = ord(char) ^ expected_serial
        mod_val = xor_val % 0x539
        expected_serial = (expected_serial + mod_val) & 0xffffffff

    return expected_serial
```

**Points clés** :
- `& 0xffffffff` → simule 32-bit unsigned (débordement en C)
- XOR + modulo à chaque itération → état change dynamiquement
- 4ème char contrôle le seed initial

---

## Exploitation

### Étape 1 : Choisir un login valide
```python
username = "abcdef"  # Min 6 chars, pas de contrôle
```

### Étape 2 : Générer le serial
```bash
nano /tmp/script.py #avec le script python
python /tmp/script.py
#Resultat du script:
# Login:  abcdef
# Serial: 6232802
```

### Étape 3 : Login
```bash
./level05
-> Enter Login: abcdef
-> Enter Serial: 6232802 #(résultat du Python)
Authenticated!
$ cat /home/users/level07/.pass
GbcPDRgsFK77LNnnuh7QyFYA2942Gp8yKj9KrWD8
```

---

## Schéma complet

```
Login: "abcdef"
  ↓
[1] Seed = (login[3] ^ 0x1337) + 0x5eeded
  ↓
[2] Loop: for each char, serial += (char ^ serial) % 0x539
  ↓
[3] Result = final serial
  ↓
Compare avec input utilisateur
```

**Flag** : `GbcPDRgsFK77LNnnuh7QyFYA2942Gp8yKj9KrWD8`