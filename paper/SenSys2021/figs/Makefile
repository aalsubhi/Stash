DATAPATH_LCAP_WORST = Data/largeCapWorst
OUTPUT_LCAP_WORST_SensCoverage = sensingCoverage_LargeCapWorst_15m_3mLow1p1_3moff
OUTPUT_LCAP_WORST_T1 = LargeCapWorst_15m_3mLow1p1_3moff_t1
OUTPUT_LCAP_WORST_T2 = LargeCapWorst_15m_3mLow1p1_3moff_t2
OUTPUT_LCAP_WORST_T3 = LargeCapWorst_15m_3mLow1p1_3moff_t3

DATAPATH_SCAP_WORST = Data/samllCapWorst
OUTPUT_SCAP_WORST_SensCoverage = sensingCoverage_SmallCapWorst_15m_10shigh_20soff
OUTPUT_SCAP_WORST_T1 = SmallCapWorst_15m_10shigh_20soff_t1
OUTPUT_SCAP_WORST_T2 = SmallCapWorst_15m_10shigh_20soff_t2
OUTPUT_SCAP_WORST_T3 = SmallCapWorst_15m_10shigh_20soff_t3


DATAPATH_STASH_BEST = Data/slushCapBest
OUTPUT_STASH_BEST_SensCoverage = sensingCoverage_slushCapBest_20m_12m_3mLow1p1_3moff_8m_10shigh_20s
OUTPUT_STASH_BEST_T1 = slushCapBest_20m_12m_3mLow1p1_3moff_8m_10shigh_20s_t1
OUTPUT_STASH_BEST_T2 = slushCapBest_20m_12m_3mLow1p1_3moff_8m_10shigh_20s_t2
OUTPUT_STASH_BEST_T3 = slushCapBest_20m_12m_3mLow1p1_3moff_8m_10shigh_20s_t3

DATAPATH_INDOORACT = Data/IndoorActivity
OUTPUT_INDOORACT_SensCoverage = sensingCoverage_IndoorActivity
OUTPUT_INDOORACT_T1 = indoorActivity_t1
OUTPUT_INDOORACT_T2 = indoorActivity_t2
OUTPUT_INDOORACT_T3 = indoorActivity_t2

plot:
	rscript plotSensingCoverage.r $(DATAPATH_LCAP_WORST)/sensingCoverage.csv  100 $(OUTPUT_LCAP_WORST_SensCoverage)
	rscript plotAvailability.r $(DATAPATH_LCAP_WORST)/t1/LargeCap.csv SlushCap.csv SmallCap.csv 1000 $(OUTPUT_LCAP_WORST_T1)
	rscript plotAvailability.r $(DATAPATH_LCAP_WORST)/t2/LargeCap.csv SlushCap.csv SmallCap.csv 1000 $(OUTPUT_LCAP_WORST_T2)
	rscript plotSensingCoverage.r $(DATAPATH_SCAP_WORST)/sensingCoverage.csv 109 $(OUTPUT_SCAP_WORST_SensCoverage)
	rscript plotAvailability.r $(DATAPATH_SCAP_WORST)/t1/LargeCap.csv SlushCap.csv SmallCap.csv 1000 $(OUTPUT_SCAP_WORST_T1)
	rscript plotAvailability.r $(DATAPATH_SCAP_WORST)/t2/LargeCap.csv SlushCap.csv SmallCap.csv 1000 $(OUTPUT_SCAP_WORST_T2)
	rscript plotAvailability.r $(DATAPATH_SCAP_WORST)/t3/LargeCap.csv SlushCap.csv SmallCap.csv 1000 $(OUTPUT_SCAP_WORST_T3)
	rscript plotSensingCoverage.r $(DATAPATH_STASH_BEST)/sensingCoverage.csv 100 $(OUTPUT_STASH_BEST_SensCoverage)
	rscript plotAvailability.r $(DATAPATH_STASH_BEST)/t1/LargeCap.csv SlushCap.csv SmallCap.csv 1300 $(OUTPUT_STASH_BEST_T1)
	rscript plotAvailability.r $(DATAPATH_STASH_BEST)/t2/LargeCap.csv SlushCap.csv SmallCap.csv 1300 $(OUTPUT_STASH_BEST_T2)
	rscript plotAvailability.r $(DATAPATH_STASH_BEST)/t3/LargeCap.csv SlushCap.csv SmallCap.csv 1300 $(OUTPUT_STASH_BEST_T3)
	rscript plotSensingCoverage.r $(DATAPATH_INDOORACT)/sensingCoverage.csv 100 $(OUTPUT_INDOORACT_SensCoverage)
	rscript plotAvailability.r $(DATAPATH_INDOORACT)/t1/LargeCap.csv SlushCap.csv SmallCap.csv 1300 $(OUTPUT_INDOORACT_T1)
	rscript plotAvailability.r $(DATAPATH_INDOORACT)/t2/LargeCap.csv SlushCap.csv SmallCap.csv 1300 $(OUTPUT_INDOORACT_T2)
	rscript plotAvailability.r $(DATAPATH_INDOORACT)/t3/LargeCap.csv SlushCap.csv SmallCap.csv 1300 $(OUTPUT_INDOORACT_T3)



	
