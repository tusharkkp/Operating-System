
#!/bin/bash

while true
do
    echo ""
    echo "===== FILE AND DIRECTORY OPERATIONS ====="
    echo "1. Create a file"
    echo "2. Display file contents"
    echo "3. Copy a file"
    echo "4. Move a file"
    echo "5. Rename a file"
    echo "6. Delete a file"
    echo "7. Create a directory"
    echo "8. List directory contents"
    echo "9. Remove a directory"
    echo "10. Display current directory"
    echo "11. Exit"

    echo ""
    read -p "Enter your choice: " ch

    case $ch in

    1)
        read -p "Enter file name: " f
        touch "$f"
        echo "File created successfully."
        ;;

    2)
        read -p "Enter file name: " f
        if [ -f "$f" ]; then
            cat "$f"
        else
            echo "File does not exist."
        fi
        ;;

    3)
        read -p "Enter source file: " src
        read -p "Enter destination: " dest
        cp "$src" "$dest"
        echo "File copied."
        ;;

    4)
        read -p "Enter source file: " src
        read -p "Enter destination: " dest
        mv "$src" "$dest"
        echo "File moved."
        ;;

    5)
        read -p "Enter old file name: " old
        read -p "Enter new file name: " new
        mv "$old" "$new"
        echo "File renamed."
        ;;

    6)
        read -p "Enter file name: " f
        rm -i "$f"
        ;;

    7)
        read -p "Enter directory name: " d
        mkdir -p "$d"
        echo "Directory created."
        ;;

    8)
        read -p "Enter directory name (or .): " d
        ls -l "$d"
        ;;

    9)
        read -p "Enter directory name: " d
        rmdir "$d"
        echo "Directory removed if empty."
        ;;

    10)
        pwd
        ;;

    11)
        echo "Exiting..."
        break
        ;;

    *)
        echo "Invalid choice!"
        ;;

    esac
done
