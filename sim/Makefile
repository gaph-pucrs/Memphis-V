CONFIG_DIR ?= ./config
APPLICATIONS ?= ./applications
SCENARIOS	 ?= ./scenarios

hw-%:
	@echo "[Hardware] compiling $* NoC..."
	@mint testcase $(CONFIG_DIR)/testcase_4x4_alexnet_$*.yaml

run-scalar:
	@echo "[Setup] preparing isolated environment for testcase_4x4_alexnet_scalar..."
	@echo "" > ./testcase_4x4_alexnet_scalar/active_config.mk
	@$(MAKE) _sim ACTIVE_TESTCASE=testcase_4x4_alexnet_scalar APP=alexnet_scalar_applications SCENARIO=alexnet_scalar_scenario

run-v64:
	@echo "[Setup] preparing isolated environment for testcase_4x4_alexnet_v64..."
	@echo "VLEN = 64" > ./testcase_4x4_alexnet_v64/active_config.mk
	@echo "ARCH = rv32imac_zicsr_zve32x_zvl64b" >> ./testcase_4x4_alexnet_v64/active_config.mk
	@echo "VFLAGS = -mrvv-vector-bits=zvl" >> ./testcase_4x4_alexnet_v64/active_config.mk
	@$(MAKE) _sim ACTIVE_TESTCASE=testcase_4x4_alexnet_v64 APP=alexnet_v64_applications SCENARIO=alexnet_v64_scenario

run-v128:
	@echo "[Setup] preparing isolated environment for testcase_4x4_alexnet_v128..."
	@echo "VLEN = 128" > ./testcase_4x4_alexnet_v128/active_config.mk
	@echo "ARCH = rv32imac_zicsr_zve32x_zvl128b" >> ./testcase_4x4_alexnet_v128/active_config.mk
	@echo "VFLAGS = -mrvv-vector-bits=zvl" >> ./testcase_4x4_alexnet_v128/active_config.mk
	@$(MAKE) _sim ACTIVE_TESTCASE=testcase_4x4_alexnet_v128 APP=alexnet_v128_applications SCENARIO=alexnet_v128_scenario

run-v256:
	@echo "[Setup] preparing isolated environment for testcase_4x4_alexnet_v256..."
	@echo "VLEN = 256" > ./testcase_4x4_alexnet_v256/active_config.mk
	@echo "ARCH = rv32imac_zicsr_zve32x_zvl256b" >> ./testcase_4x4_alexnet_v256/active_config.mk
	@echo "VFLAGS = -mrvv-vector-bits=zvl" >> ./testcase_4x4_alexnet_v256/active_config.mk
	@$(MAKE) _sim ACTIVE_TESTCASE=testcase_4x4_alexnet_v256 APP=alexnet_v256_applications SCENARIO=alexnet_v256_scenario

_sim: _compile_app _deploy_scenario
	@echo "[Simulation] starting $(ACTIVE_TESTCASE) testcase..."
	@echo "[Simulation] deployed $(SCENARIO) scenario"
	@mint simulate $(ACTIVE_TESTCASE)/$(SCENARIO) --nogui

_compile_app:
	@echo "[Software] compiling $(APPLICATIONS)/$(APP).yaml"
	@mint applications $(ACTIVE_TESTCASE) $(APPLICATIONS)/$(APP).yaml

_deploy_scenario:
	@echo "[Scenario] generating $(SCENARIOS)/$(SCENARIO).yaml..."
	@mint scenario $(ACTIVE_TESTCASE) $(SCENARIOS)/$(SCENARIO).yaml
