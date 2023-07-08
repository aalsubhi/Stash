

slush.app5:(temperature sensing):
sensing tempreture every ~10 seconds using TimerA0 (fires every 0.5s) and CusTARD. Then write it to FRAM. When the radio is available, sends the whenever there is a new reading.

slush.app6:(activity monitoring):
 accelerator is used to estimate human activity. The accelerator fires interrupt every~2.2s based on the selected FIFO size (26 samples) and the selected sampling rate (12.5HZ).

test Apps:
Multiple sensing apps using one ADC sensor or two with different sampling rates.