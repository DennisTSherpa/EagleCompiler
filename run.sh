if [ "$#" -lt 1 ]
then
    echo "Please supply an Eagle program input file name."
    exit 1
fi
if [ "$(uname -s)" = "Darwin" ]
then
    ./eagle -m $1
else
    ./eagle $1
fi
TARGET="${1%.*}"
gcc ${TARGET}.s -o ${TARGET}
./${TARGET}
echo $?

