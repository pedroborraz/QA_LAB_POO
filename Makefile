BUILD_DIR ?= build

.PHONY: all roda verifica limpa

all:
	@cmake -B $(BUILD_DIR) -S .
	@cmake --build $(BUILD_DIR)

roda: all
	@./$(BUILD_DIR)/programa_demonstracao

verifica: all
	@./$(BUILD_DIR)/programa_demonstracao | tee $(BUILD_DIR)/saida.log
	@tail -n 1 $(BUILD_DIR)/saida.log | grep -q "^vivos=0$$"

limpa:
	@rm -rf $(BUILD_DIR)
