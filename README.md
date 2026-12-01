# Compilador (Flex + Bison)

Compila a linguagem do grupo até o Assembly da máquina hipotética do Aho.

## Dependências
gcc, make, cmake, flex, bison

## Como rodar
```bash
make                          # compila o projeto e traduz inputs/input.txt
make INPUT=inputs/ok.txt      # traduz outro arquivo
make programas                # traduz todos os problemas de programas/
make test                     # casos válidos e inválidos
make clean                    # apaga a pasta build/
```

Direto, depois de compilar:
```bash
./build/compilador programas/p1_expressao_caso1.txt          # grava em saida/
./build/compilador programas/p1_expressao_caso1.txt outra/   # escolhe a pasta
```

## Saída
Para `programa.txt`:

| Arquivo | Conteúdo |
|---|---|
| `saida/programa.ci` | tabela de símbolos, código de três endereços e quádruplas |
| `saida/programa.asm` | código-alvo |

Se houver erro léxico, sintático ou semântico, nada é gerado. Programas com `float`
geram só o código intermediário.

## Executando no simulador
1. Abra o simulador do Moodle.
2. Apague a **Memória inicial** (os valores são definidos no próprio programa).
3. Clique em **Abrir .asm**, escolha o arquivo em `saida/`, depois **Preparar código** e **Executar**.
4. Confira os valores no quadro **Memória**.

## Organização
| Arquivo | Conteúdo |
|---|---|
| `src/lexer.l` | análise léxica |
| `src/parser.y` | gramática e erros sintáticos |
| `src/tabela.c`, `.h` | tabela de símbolos e escopos |
| `src/semantico.c`, `.h` | verificação de tipos e ações semânticas |
| `src/intermediario.c`, `.h` | quádruplas, temporários e rótulos |
| `src/assembly.c`, `.h` | geração do código-alvo (Assembly) |
| `src/saida.c`, `.h` | mensagens de erro, utilitários e impressão |
| `src/main.c` | executa as etapas e grava as saídas |
| `programas/` | problemas do trabalho |
