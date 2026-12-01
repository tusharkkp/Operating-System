
#!/bin/bash

echo "Disk Space Usage of File System"
echo "--------------------------------"

df -h

echo "--------------------------------"
echo "Disk usage details:"
df -h --output=size,used,avail,pcent,target
