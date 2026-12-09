# Testes

A Hurtip possui uma estrutura de testes organizada por responsabilidade, separando testes unitários e programas de integração.

## Organização

```text
tests/
├── CMakeLists.txt
├── compare_numeric.py
├── run_test.cmake
├── arrays/
├── console/
│   ├── inputs/
│   └── modules/
├── environment/
├── functions/
├── import/
│   └── math/
│       ├── valid/
│       │   ├── edge_cases/
│       │   ├── hyperbolic/
│       │   ├── integration/
│       │   ├── logarithms/
│       │   ├── roots/
│       │   └── trigonometry/
│       └── validation/
├── infrastructure/
│   ├── compare_numeric_test.py
│   └── console_flush_test.py
├── lexer/
├── modules/
├── operators/
│   └── edge_cases/
├── parser/
├── precision/
├── programs/
├── scopes/
└── variables/
```

A estrutura separa os testes de acordo com a responsabilidade
de cada componente.

Os testes de funções matemáticas pertencem a `import/math/`,
enquanto os testes de operadores da linguagem pertencem a
`operators/`.

Os testes da própria infraestrutura de validação ficam em
`infrastructure/`.

## Áreas cobertas

A suíte contempla verificações para:

- Declaração e atualização de variáveis.
- Escopos locais e globais.
- Isolamento de variáveis em blocos.
- Comportamento de `if` e `else`.
- Loops, `break` e `continue`.
- Inicialização, condição e incremento de loops `for`.
- Incrementos de variáveis com o operador `++`.
- Funções, parâmetros e recursividade.
- Resolução de funções e Function Shadowing.
- Entrada e saída de dados pelo terminal.
- Preservação de espaços e quebras de linha.
- Validação de argumentos e falhas de leitura.
- Disponibilidade imediata da saída.
- Sistema de módulos.
- Isolamento de ambientes entre módulos.
- Persistência de estado dos módulos.
- Reutilização de módulos com aliases.
- Dependências aninhadas e circulares.
- Falhas durante o carregamento de módulos.
- Recuperação do interpretador após erros.
- Importação de bibliotecas nativas.
- Aliases de bibliotecas.
- Bibliotecas e funções inexistentes.
- Argumentos e tipos inválidos.
- Erros léxicos e sintáticos.
- Criação, acesso e atribuição em arrays.
- Arrays com diferentes tipos e arrays aninhados.
- Índices inválidos e fora dos limites.
- Operações matemáticas com valores finitos e especiais.
- Divisão por zero e resultados NaN.
- Propagação de infinito e NaN.
- Comparações envolvendo valores numéricos especiais.
- Preservação de zeros com sinal.
- Overflow, underflow e valores subnormais.
- Precisão numérica e notação científica.
- Validação da infraestrutura de comparação numérica.

## Testes unitários

O Lexer possui 13 verificações unitárias, cobrindo palavras reservadas, identificadores, valores, operadores, delimitadores, comentários, posições dos tokens e erros léxicos.

O Parser possui 40 verificações unitárias, cobrindo declarações, expressões, precedência, funções, estruturas de controle, sintaxe inválida e validação da entrada de tokens.

Essas verificações são executadas pelos respectivos executáveis de testes unitários, não necessariamente como casos independentes do CTest.

## Testes de entrada e saída de dados

O diretório `tests/console/` concentra os testes das funções
internas `read()`, `write()` e sua integração com `view()`.

A cobertura inclui 27 testes registrados no CTest:

- 8 testes de saída com `write()`.
- 17 testes de entrada com `read()`.
- 2 testes de disponibilidade imediata da saída.

Os testes verificam argumentos, formatação, preservação de
espaços, linhas vazias, múltiplas leituras, EOF, retornos,
avaliação de expressões e integração com funções e módulos.

### Arquivos de entrada

Os arquivos utilizados como entrada padrão estão localizados
em `tests/console/inputs/`.

A opção `INPUT_FILE` permite fornecer dados ao programa
durante a execução automatizada.

O arquivo `.gitattributes` preserva o conteúdo original
dos arquivos de entrada, incluindo espaços e terminações
de linha intencionais.

### Comparação exata da saída

A opção `EXACT_OUTPUT` permite verificar espaços e quebras
de linha sem aplicar a normalização textual convencional.

A saída esperada é representada em hexadecimal para evitar
a perda de espaços durante a passagem de argumentos ao CMake.

### Testes de flush

O arquivo `tests/infrastructure/console_flush_test.py`
utiliza subprocessos para verificar a disponibilidade da
saída antes do encerramento do programa.

Os testes verificam a saída de `write()` durante a execução
e a disponibilidade da mensagem de `read()` antes do envio
dos dados de entrada.

A infraestrutura utiliza limites de tempo para evitar
bloqueios indefinidos durante os testes.

## Testes de Function Shadowing

A suíte possui 10 testes específicos de resolução de funções.

A cobertura inclui:

- Prioridade de funções personalizadas.
- Prioridade do namespace atual.
- Resolução de funções globais.
- Chamadas qualificadas.
- Recursividade.
- Ordem de declaração.
- Validação de argumentos.
- Declarações duplicadas.
- Funções inexistentes.

A integração com `read()` também é verificada pelos testes
de Console I/O.

## Testes de arrays

A suíte inclui testes específicos para:

| Teste | Validação |
|---|---|
| `array_creation` | Criação de arrays |
| `array_mixed` | Elementos de diferentes tipos |
| `array_nested` | Arrays aninhados |
| `array_assignment` | Modificação de elementos |
| `array_length` | Propriedade `length` |
| `array_negative_index` | Índice negativo |
| `array_fractional_index` | Índice fracionário |
| `array_out_of_range` | Índice fora dos limites |
| `array_invalid_object` | Acesso a objeto que não é array |

## Testes de módulos

A suíte de módulos cobre:

| Área | Validação |
|---|---|
| Isolamento | Separação dos ambientes dos módulos |
| Estado | Persistência de variáveis entre chamadas |
| Aliases | Associação e reutilização de aliases |
| Dependências aninhadas | Carregamento de dependências |
| Dependências circulares | Identificação de ciclos |
| Dependências ausentes | Tratamento de arquivos inexistentes |
| Falhas de execução | Erros durante a inicialização |
| Recuperação | Restauração do estado após falhas |

## Testes da biblioteca matemática

Os testes da biblioteca `math` são separados entre operações
válidas e validação de argumentos.

O diretório `tests/import/math/valid/` organiza os testes por
categoria:

| Diretório | Responsabilidade |
|---|---|
| `edge_cases/` | Casos extremos e valores numéricos especiais |
| `hyperbolic/` | Funções hiperbólicas |
| `integration/` | Importação, aliases e comportamento integrado |
| `logarithms/` | Funções logarítmicas |
| `roots/` | Operações de raiz |
| `trigonometry/` | Funções trigonométricas |

O diretório `tests/import/math/validation/` concentra os testes
que verificam a rejeição de argumentos e tipos inválidos.

### Casos extremos

A cobertura numérica inclui:

| Categoria | Validação |
|---|---|
| Aritmética | Soma, subtração, multiplicação e divisão |
| Inverso | Divisão por zero e preservação de sinais |
| Potenciação | Expoentes especiais, NaN e infinito |
| Raízes | Domínio, sinais e valores extremos |
| Exponencial | Overflow, underflow e valores subnormais |
| Logaritmos | Zero, domínio inválido e infinito |
| Trigonometria | Funções diretas, inversas e atan2 |
| Funções hiperbólicas | Funções diretas e inversas |
| Arredondamento | floor, ceil, round e trunc |
| Resto | Sinais, divisores nulos e valores especiais |
| Valor absoluto | Magnitude e remoção do sinal negativo |
| Hipotenusa | Magnitudes extremas e valores especiais |
| Sinal | NaN, infinito e zeros com sinal |

Os testes verificam os resultados numéricos esperados, incluindo
as exceções às regras gerais de propagação de NaN.

## Testes de operadores

Os testes de operadores nativos são independentes da biblioteca
matemática e estão localizados em `tests/operators/edge_cases/`.

| Teste | Validação |
|---|---|
| `operators_arithmetic_special_values` | Operações aritméticas com valores especiais |
| `operators_division_special_values` | Divisão por zero, NaN e infinito |
| `operators_comparison_special_values` | Igualdade, desigualdade e ordenação |
| `operators_unary_special_values` | Operadores unários e incremento prefixado |

Essa separação permite validar o comportamento do interpretador
sem depender da importação da biblioteca `math`.

## Testes de representação numérica

O diretório `tests/precision/` contém testes dedicados
à representação textual dos números.

O teste `numeric_output_special_values` verifica 18 resultados,
incluindo:

- Representação canônica de NaN.
- Infinitos positivos e negativos.
- Preservação de zeros com sinal.
- Precisão de números finitos e subnormais.
- Arrays simples, aninhados e de tipos mistos.
- Preservação da saída de booleanos e strings.

Esse teste utiliza comparação textual, sem tolerância
numérica, para detectar diferenças na representação dos valores.

## Comparação de resultados numéricos

O arquivo `tests/compare_numeric.py` implementa a comparação
numérica utilizada pelos testes de integração.

Os testes que precisam desse comportamento são registrados no
CMake utilizando a opção `NUMERIC_COMPARISON`.

O comparador utiliza as seguintes regras:

| Categoria | Regra de comparação |
|---|---|
| Números finitos não nulos | Tolerância relativa de 1e-12 |
| Tolerância absoluta | Zero |
| NaN | Aceita NaN independentemente do sinal |
| Infinito | Exige igualdade de sinal |
| Zero | Exige igualdade de sinal |
| Zero e valor não nulo | Considerados diferentes |
| Texto | Comparação exata |
| Quantidade de linhas | Deve corresponder à saída esperada |

A ausência de tolerância absoluta evita que números muito pequenos
sejam incorretamente considerados iguais a zero.

Por exemplo:

| Resultado obtido | Resultado esperado | Comparação |
|---|---|---|
| 3.0000000000000004 | 3 | Aceita |
| nan | -nan | Aceita |
| inf | -inf | Rejeita |
| 0 | -0 | Rejeita |
| 0 | 1e-308 | Rejeita |
| 1e-308 | 2e-308 | Rejeita |
| -1e-100 | 1e-100 | Rejeita |

A comparação numérica é utilizada exclusivamente pela
infraestrutura de testes e não modifica a semântica dos
operadores de comparação da linguagem.

## Testes de infraestrutura

O arquivo `tests/infrastructure/compare_numeric_test.py` utiliza
o módulo `unittest` do Python para validar o próprio comparador.

As verificações incluem:

- Comparação de NaN.
- Comparação de infinitos.
- Distinção entre zeros com sinal.
- Comparação entre zero e valores não nulos.
- Comparação de números pequenos e subnormais.
- Aplicação da tolerância relativa.
- Comparação de resultados textuais.

O teste é registrado no CTest como `infrastructure_compare_numeric`.

## Integração com CTest

O projeto integra os testes ao CMake:

```cmake
include(CTest)

if(BUILD_TESTING)
    add_subdirectory(tests)
endif()
```

O arquivo `tests/CMakeLists.txt` cadastra os testes de integração e os executáveis unitários.

## Executar os testes

Compile o projeto:

```bash
cmake -S . -B build
cmake --build build
```

Execute toda a suíte:

```bash
ctest --test-dir build --output-on-failure
```

Execute os testes de entrada e saída:

    ctest --test-dir build -R '^console_' --output-on-failure

Execute os testes de Function Shadowing:

    ctest --test-dir build -R '^shadowing_' --output-on-failure

Execute testes de arrays:

```bash
ctest --test-dir build -R array --output-on-failure
```

Execute testes de módulos:

```bash
ctest --test-dir build -R module --output-on-failure
```

Execute os testes da biblioteca matemática:

```bash
ctest --test-dir build -R '^math_' --output-on-failure
```

Execute os testes de operadores:

```bash
ctest --test-dir build -R '^operators_' --output-on-failure
```

Execute os testes de infraestrutura:

```bash
ctest --test-dir build -R '^infrastructure_' --output-on-failure
```

Execute diretamente os testes do comparador numérico:

```bash
python3 tests/infrastructure/compare_numeric_test.py
```

Liste os testes registrados sem executá-los:

```bash
ctest --test-dir build -N
```

Execute os testes unitários individualmente:

```bash
./build/tests/lexer_tests
./build/tests/parser_tests
```

Os comandos acima pressupõem que os executáveis estejam sendo gerados nesses caminhos pela configuração atual do CMake.


## Requisitos da infraestrutura de testes

A execução da suíte utiliza CMake, CTest e Python 3.

O Python é utilizado na comparação numérica, nos testes
unitários do comparador e nos testes de flush da saída.

## Portabilidade numérica

Os testes numéricos consideram o comportamento de ponto
flutuante IEEE 754 nas plataformas compatíveis.

A Hurtip padroniza a representação textual de NaN,
infinitos e zeros com sinal.

Pequenas diferenças nos resultados de operações em ponto
flutuante ainda podem ocorrer entre compiladores e plataformas.

O comparador numérico permite diferenças que respeitam
as regras de comparação estabelecidas.

Os testes de representação textual verificam diretamente
a saída produzida pelo interpretador, sem tolerância numérica.

A validação em diferentes plataformas deve ser realizada antes
de considerar a compatibilidade numérica confirmada.

## Documentação relacionada

- [Variáveis e valores](features/variables-and-values.md)
- [Operadores e expressões](features/operators-and-expressions.md)
- [Bibliotecas nativas](features/native-libraries.md)
- [Referência da linguagem](language-reference.md)
