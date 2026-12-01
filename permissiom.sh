
#!/bin/bash

echo "File Permission Management"

read -p "Enter file or directory name: " file

if [ -e "$file" ]; then

    echo "Current Permissions:"
    ls -l "$file"

    echo "Setting permissions to 755..."
    chmod 755 "$file"

    echo "New Permissions:"
    ls -l "$file"

else
    echo "File or directory does not exist!"
fi
