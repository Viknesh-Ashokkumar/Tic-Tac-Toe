#!/bin/bash

echo "AI Player (Player O) starting..."

MOVES=(1 2 3 4 5 6 7 8 9)
SHUFFLED=($(shuf -e "${MOVES[@]}"))

for POS in "${SHUFFLED[@]}"; do
    echo "AI choosing position: $POS"
    mosquitto_pub -h localhost -p 1883 -t tictactoe/move -m "O:$POS"
    sleep 2
done

echo "AI Player done."
