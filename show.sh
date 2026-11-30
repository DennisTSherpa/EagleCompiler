if [ "$#" -lt 1 ]
then
    echo "Please supply an Eagle program input file name."
    exit 1
fi
make && ./eagle -p $1 && dot -Tpng ast.dot -o ast.png && open ast.png

