#!/bin/bash
# Auto-rebuild & relaunch lab02 whenever lab02.cpp is saved
cd "$(dirname "$0")"
trap 'pkill -x lab02' EXIT
last=$(stat -c %Y lab02.cpp)
echo "Watching lab02.cpp ... (Ctrl+C to stop)"
g++ lab02.cpp -o lab02 -lGL -lGLU -lglut && ./lab02 &
while true; do
    now=$(stat -c %Y lab02.cpp)
    if [ "$now" != "$last" ]; then
        last=$now
        if g++ lab02.cpp -o lab02 -lGL -lGLU -lglut; then
            pkill -x lab02   # close old window
            ./lab02 &        # relaunch with new scene
        fi
    fi
    sleep 1
done
