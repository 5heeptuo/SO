
#!/bin/bash

verbose=0

if [ "$#" -eq 1 ]; then
    nom="$1"
elif [ "$#" -eq 2 ] && [ "$1" = "-v" ]; then
    verbose=1
    nom="$2"
else
    echo "Usage: ./comptaps.sh [-v] nom"
    exit 1
fi

nom="${nom##*/}"

# Esperar 1 segundo
sleep 1

# Contar los procesos con este nombre
num=$(ps -e -o comm= | awk -v nom="$nom" '
    $1 == nom { count++ }
    END { print count+0 }
')

# Mostrar el resultado si se usa -v
if [ "$verbose" -eq 1 ]; then
    echo "Hi ha $num instàncies del programa $nom"
fi

# Devolver el numero de procesos
exit "$num"
