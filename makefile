INPUT  ?= inputs/input.txt

TARGET = compilador

.PHONY: run build programas test clean

run: build
	./build/${TARGET} $(INPUT)

build:
	cmake -S . -B build
	cmake --build build

# Gera o código intermediário e o Assembly de todos os problemas em saida/
programas: build
	@for f in programas/*.txt; do \
		./build/${TARGET} $$f saida > /dev/null && echo "OK      $$f" || echo "FALHOU  $$f"; \
	done

# Os programas válidos devem compilar; os "erros_*" devem falhar.
test: build
	@for f in inputs/input.txt inputs/ok.txt programas/*.txt; do \
		./build/${TARGET} $$f build/testes > /dev/null 2>&1 && echo "PASSOU  $$f" || echo "FALHOU  $$f (esperado sucesso)"; \
	done
	@for f in inputs/erros_*.txt inputs/sem_principal.txt; do \
		./build/${TARGET} $$f build/testes > /dev/null 2>&1 && echo "FALHOU  $$f (esperado erro)" || echo "PASSOU  $$f"; \
	done

clean:
	rm -rf build
