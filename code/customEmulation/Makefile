IV_PATH = /Users/arwaalsubhi/Slush_Cap_Buffet/experimentData/IV_Curves
RESULT_PATH = /Users/arwaalsubhi/Slush_Cap_Buffet/experimentData/Results
LOG_PATH = /Users/arwaalsubhi/Slush_Cap_Buffet/code/loggingDataUsingMSP430FR5994/PC_logging
EMULATE_PATH = /Users/arwaalsubhi/Slush_Cap_Buffet/experimentData/custom_Ekho_Emulator_revE
EMULATOR = /dev/cu.usbmodem4704141
LOGGER = /dev/cu.usbmodem1413

run:
	cd $(EMULATE_PATH);\
	./emulate.out  $(EMULATOR) $(IV_PATH)/IV@36/IV@36_voltageScaleUp_3.ekhoivs $(IV_PATH)/IV@110/IV@110.ekhoivs $(emulate_l_t) $(emulate_h_t) $(emulate_zero_t) $(emulate_t) & $(LOG_PATH)/logData $(LOGGER) $(log_t) $(RESULT_PATH)/$(output)

plot:
	rscript plotData.r $(RESULT_PATH)/$(output1) $(RESULT_PATH)/$(output2) $(RESULT_PATH)/$(output3)
