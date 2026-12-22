#!/usr/bin/bash

echo "ADD_TIMER
START_TIMERS
1s
4s
2s
1s
END_TIMERS
START_TIMER
" > /dev/ttyACM0
