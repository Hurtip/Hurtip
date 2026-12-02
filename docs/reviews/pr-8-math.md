# Revisão do Pull Request #8 — Biblioteca Math

**Última atualização:** 01/12/2026

> **Nota histórica:** as seções 1 a 8 registram a etapa original
> da revisão, realizada em 30/11/2026. Algumas decisões, estruturas
> de diretórios e contagens de testes foram posteriormente
> atualizadas. Consulte a seção 9 para acompanhar essa evolução.

## Colaboradores

- Implementação original: J9OOOO
- Revisão e integração: João

## 1. Contexto

Este documento registra a revisão técnica do Pull Request #8, responsável pela
implementação da biblioteca nativa `math` na linguagem Hurtip.

O objetivo da revisão é avaliar a implementação, verificar o comportamento das
funções matemáticas, melhorar a organização interna do código e garantir que os
testes automatizados cubram os principais cenários de utilização e validação.

A revisão também busca manter a consistência dos padrões utilizados no projeto,
especialmente na organização dos testes e no registro das execuções pelo CMake.

**Status:** revisão técnica em andamento.

## 2. Implementação da biblioteca Math

Arquivo principal:

`src/libraries/math.cpp`

A biblioteca disponibiliza operações matemáticas, funções trigonométricas,
funções hiperbólicas, logaritmos, arredondamento, raízes e constantes
matemáticas.

Durante a revisão, foi realizada uma refatoração das validações de argumentos
para reduzir duplicação e padronizar o tratamento de erros.

### 2.1. Helpers internos

Foram introduzidos dois helpers no namespace anônimo:

- `validateArgumentCount(arguments, expected, functionName)`
- `getNumericArgument(arguments, index, functionName, expectedTypeMessage)`

O primeiro centraliza a validação da quantidade de argumentos recebidos.

O segundo realiza a extração e validação de argumentos numéricos utilizando
`std::get_if<double>`.

Essa abordagem reduz a repetição de verificações nas funções da biblioteca e
facilita a manutenção.

### 2.2. Tratamento de erros

As funções que exigem uma quantidade específica de argumentos utilizam
validações centralizadas.

Também foram revisados os casos de divisão por zero:

- `div()` lança `std::runtime_error("Division by zero")` quando o denominador é
  zero.
- `inv()` lança `std::runtime_error("Division by zero")` quando o argumento é
  zero.
- `mod()` preserva o comportamento de `std::fmod` para divisor zero, sem
  introduzir uma exceção adicional.

As constantes `PI`, `E` e `PHI` mantêm suas mensagens específicas de validação:

- `PI takes no arguments`
- `E takes no arguments`
- `PHI takes no arguments`

Essas mensagens foram preservadas para manter a compatibilidade com os testes
existentes.

### 2.3. Organização dos includes

Os includes de `math.cpp` foram padronizados:

```cpp
#include "hurtip/libraries/math.hpp"

#include <cmath>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
```

Também foi revisada a indentação das chamadas de registro das funções
matemáticas.

## 3. Organização dos testes

Os testes da biblioteca Math estão organizados em:

`tests/import/math/`

A estrutura separa os cenários de comportamento válido, validação de argumentos
e casos extremos.

```text
tests/import/math/
├── valid/
└── validation/
    ├── edge_cases/
    ├── invalid_arguments/
    └── invalid_types/
        ├── arithmetic/
        ├── trigonometry/
        ├── hyperbolic/
        ├── logarithms/
        ├── rounding/
        ├── roots/
        └── other/
```

### 3.1. Testes de comportamento válido

Diretório:

`tests/import/math/valid/`

Contém 14 testes voltados à importação, utilização e comportamento esperado das
funções matemáticas.

Esses testes verificam operações e resultados válidos da biblioteca.

### 3.2. Casos extremos

Diretório:

`tests/import/math/validation/edge_cases/`

Contém 2 testes específicos:

- `math_division_by_zero_test.hurtip`
- `math_inverse_zero_test.hurtip`

Esses testes verificam o comportamento das operações `div()` e `inv()` diante de
argumentos que provocam divisão por zero.

### 3.3. Argumentos inválidos

Diretório:

`tests/import/math/validation/invalid_arguments/`

Agrupa os testes que verificam chamadas com quantidade incorreta de argumentos.

Os arquivos seguem o padrão:

`*_invalid_arguments_test.hurtip`

### 3.4. Tipos inválidos

Diretório:

`tests/import/math/validation/invalid_types/`

Os testes verificam o comportamento das funções matemáticas quando recebem
argumentos de tipos incompatíveis com suas operações.

Foram organizados **34 arquivos em sete famílias matemáticas**.

| Família      | Funções                                | Testes |
| ------------ | -------------------------------------- | -----: |
| arithmetic   | abs, div, inv, mod, mul, pow, sub, sum |      8 |
| trigonometry | acos, asin, atan, atan2, cos, sin, tan |      7 |
| hyperbolic   | acosh, asinh, atanh, cosh, sinh, tanh  |      6 |
| logarithms   | exp, log, log2, log10, logHypot        |      5 |
| rounding     | ceil, floor, round, trunc              |      4 |
| roots        | cbrt, hypot, sqrt                      |      3 |
| other        | sign                                   |      1 |
| **Total**    |                                        | **34** |

A organização foi realizada sem alterar o conteúdo dos testes ou seus nomes.

Os arquivos foram movidos para suas respectivas famílias e as referências
correspondentes foram atualizadas em `tests/CMakeLists.txt`.

### 3.5. Convenções de nomenclatura

Foram mantidos os seguintes padrões:

- `*_invalid_type_test.hurtip` para testes de tipos inválidos.
- `*_invalid_arguments_test.hurtip` para testes de quantidade incorreta de
  argumentos.

A padronização facilita a identificação dos cenários e a manutenção dos
registros automatizados.

## 4. Integração com CMake

Arquivo:

`tests/CMakeLists.txt`

Os testes são registrados utilizando as funções:

- `add_hurtip_success_test(...)`
- `add_hurtip_error_test(...)`

Após a reorganização dos 34 testes de tipos inválidos, todas as referências
foram atualizadas para refletir os novos diretórios.

A conferência confirmou:

- 34 arquivos organizados.
- 34 referências atualizadas no CMake.
- Nenhuma referência apontando para a estrutura antiga.
- Nenhum arquivo restante diretamente na raiz de `invalid_types`.

A configuração foi atualizada com:

```bash
cmake -S . -B build
```

Resultado: configuração e geração concluídas sem erros.

## 5. Resultado dos testes automatizados

A suíte foi executada após as alterações na organização dos arquivos e nas
referências do CMake.

Comando utilizado:

```bash
cmake --build build -j$(nproc) && ctest --test-dir build --output-on-failure
```

**Resultado confirmado: todos os testes passaram.**

Contagem registrada para a suíte:

| Grupo                          | Quantidade |
| ------------------------------ | ---------: |
| Testes Math válidos            |         14 |
| Testes Math de validação       |         73 |
| **Total de testes Math**       |     **87** |
| **Total de testes do projeto** |    **167** |

A execução completa confirmou que a reorganização dos arquivos e a atualização
das referências não quebraram os testes automatizados.

## 6. Pontos de atenção

### 6.1. Representação de NaN e infinito

O runner de testes em `tests/run_test.cmake` compara a saída textual dos testes
de sucesso após a aplicação de `string(STRIP ...)`.

Isso significa que representações como:

- `nan`
- `-nan`
- `inf`
- `-inf`

podem apresentar diferenças entre plataformas e implementações de bibliotecas
matemáticas.

Esse comportamento merece uma avaliação futura para evitar dependência de
representações textuais específicas.

Nenhuma alteração adicional no runner foi realizada nesta etapa.

### 6.2. Compatibilidade e preservação de comportamento

As alterações na biblioteca devem preservar os comportamentos já estabelecidos,
incluindo mensagens de erro específicas e resultados numéricos esperados.

A refatoração não deve introduzir mudanças de comportamento sem justificativa
técnica e cobertura de testes correspondente.

## 7. Histórico das alterações da revisão

Nesta etapa da revisão foram realizadas as seguintes atividades:

- Refatoração das validações de argumentos em `math.cpp`.
- Introdução dos helpers `validateArgumentCount` e `getNumericArgument`.
- Revisão do tratamento de divisão por zero.
- Preservação das mensagens específicas das constantes matemáticas.
- Padronização dos includes e da indentação.
- Organização dos testes de tipos inválidos em sete famílias matemáticas.
- Movimentação de 34 arquivos.
- Atualização de 34 referências no `tests/CMakeLists.txt`.
- Reconfiguração do CMake.
- Compilação e execução da suíte completa.
- Confirmação de que todos os 167 testes passaram.

## 8. Estado atual da revisão

A implementação da biblioteca Math passou por uma revisão de organização,
validação e cobertura automatizada.

A estrutura dos testes está mais clara, com separação por finalidade e por
família matemática. As referências do CMake foram atualizadas e a suíte completa
foi executada com sucesso.

Ainda permanece como ponto de atenção a portabilidade da comparação textual de
valores especiais, como NaN e infinito.

**Status final desta etapa: revisão técnica em andamento.**

A aprovação definitiva do Pull Request depende da conclusão da revisão e da
decisão de integração.

## 9. Evolução do comportamento numérico — 01/12/2026

### 9.1. Discussão técnica

Durante a continuidade da revisão, o colaborador J9OOOO identificou
uma inconsistência entre o tratamento da divisão por zero e o
comportamento das demais funções matemáticas.

Enquanto `div()` e `inv()` interrompiam a execução diante de uma
divisão por zero, outras funções já permitiam a produção de NaN
e infinito.

A discussão também identificou a necessidade de ampliar a cobertura
dos casos extremos, especialmente aqueles relacionados ao
comportamento de ponto flutuante.

A partir dessas observações, foi realizada uma nova revisão da
semântica numérica da biblioteca e dos operadores nativos.

### 9.2. Padronização da divisão por zero

Foram removidas as verificações específicas de divisão por zero
das seguintes operações:

- Operador nativo `/`.
- Função `math.div()`.
- Função `math.inv()`.

Essas operações passaram a preservar os resultados da aritmética
de ponto flutuante, sem lançar exceções exclusivamente pela
presença de um denominador igual a zero.

| Operação | Comportamento anterior | Comportamento atualizado |
|---|---|---|
| `1 / 0` | Erro de execução | Infinito positivo |
| `-1 / 0` | Erro de execução | Infinito negativo |
| `0 / 0` | Erro de execução | NaN |
| `math.div(1, 0)` | Erro de execução | Infinito positivo |
| `math.div(0, 0)` | Erro de execução | NaN |
| `math.inv(0)` | Erro de execução | Infinito positivo |

As validações de quantidade e tipo de argumentos foram preservadas.

A mudança não introduz conversões implícitas de valores não
numéricos nem elimina os erros associados a argumentos inválidos.

### 9.3. Preservação do comportamento matemático

Foi mantido o comportamento das funções matemáticas da biblioteca
padrão do C++, incluindo as exceções às regras gerais de
propagação de NaN.

Entre os casos validados estão:

| Operação | Resultado esperado |
|---|---|
| `math.pow(infinity, 0)` | 1 |
| `math.pow(1, infinity)` | 1 |
| `math.pow(0, infinity)` | 0 |
| `math.pow(nan, 0)` | 1 |
| `math.pow(1, nan)` | 1 |
| `math.hypot(infinity, nan)` | Infinito positivo |
| `math.logHypot(infinity, nan)` | Infinito positivo |
| `math.log(0)` | Infinito negativo |
| `math.asin(2)` | NaN |
| `math.acos(4)` | NaN |
| `math.acosh(-1)` | NaN |
| `math.atanh(3)` | NaN |

Os identificadores `infinity` e `nan` representam variáveis
contendo os respectivos valores numéricos especiais.

Não foram introduzidas verificações adicionais de domínio que
alterassem desnecessariamente os resultados dessas funções.

### 9.4. Revisão da função sign

Como ajuste complementar à discussão original, a função
`math.sign()` foi revisada para preservar NaN e zeros com sinal.

| Argumento | Resultado esperado |
|---|---|
| Número positivo | 1 |
| Número negativo | -1 |
| Infinito positivo | 1 |
| Infinito negativo | -1 |
| Zero positivo | Zero positivo |
| Zero negativo | Zero negativo |
| NaN | NaN |

Essa alteração estabelece uma convenção para a função `sign`
da Hurtip, mantendo a consistência com a representação numérica
utilizada pelo runtime.

### 9.5. Ampliação da cobertura de testes

A cobertura foi ampliada para incluir:

- Operações aritméticas.
- Divisão e inverso.
- Potenciação.
- Logaritmos.
- Funções trigonométricas diretas e inversas.
- Funções hiperbólicas diretas e inversas.
- Raízes e exponenciais.
- Arredondamento.
- Resto da divisão.
- Valor absoluto.
- Hipotenusa.
- Função sign.
- Operadores aritméticos, unários e de comparação.
- Incremento prefixado.
- Overflow, underflow e valores subnormais.

Os testes de divisão por zero e inverso foram transferidos para
a categoria de comportamento válido, pois seus resultados não
representam mais erros de execução.

Os testes de operadores nativos foram separados dos testes da
biblioteca matemática.

### 9.6. Reorganização dos testes

A organização dos testes válidos passou a utilizar diretórios
específicos por responsabilidade:

```text
tests/import/math/
├── valid/
│   ├── edge_cases/
│   ├── hyperbolic/
│   ├── integration/
│   ├── logarithms/
│   ├── roots/
│   └── trigonometry/
└── validation/
    ├── invalid_arguments/
    └── invalid_types/
```

Também foram estabelecidos os diretórios:

- `tests/operators/edge_cases/`
- `tests/infrastructure/`

As referências correspondentes foram atualizadas no CMake.

### 9.7. Infraestrutura de comparação numérica

A preocupação registrada na seção 6.1 foi tratada mediante
a utilização e o aprimoramento do comparador numérico.

O arquivo `tests/compare_numeric.py` permite comparar resultados
numéricos sem depender exclusivamente de sua representação textual.

As regras estabelecidas incluem:

- Equivalência entre representações de NaN.
- Preservação do sinal de infinito.
- Distinção entre zero positivo e zero negativo.
- Rejeição de comparações entre zero e valores não nulos.
- Tolerância relativa de 1e-12.
- Tolerância absoluta igual a zero.
- Comparação exata de resultados textuais.

Também foram adicionados testes unitários para o próprio
comparador, registrados no CTest como
`infrastructure_compare_numeric`.

### 9.8. Resultados da validação

A suíte completa foi compilada e executada no ambiente Linux.

```bash
cmake --build build -j$(nproc)
ctest --test-dir build --output-on-failure
```

| Grupo | Quantidade |
|---|---:|
| Testes da biblioteca Math | 103 |
| Testes de operadores | 4 |
| Teste de infraestrutura numérica | 1 |
| Demais testes do projeto | 80 |
| **Total de testes do projeto** | **188** |
| **Testes aprovados** | **188** |
| **Testes com falha** | **0** |

A evolução da suíte, considerando as etapas registradas nesta
revisão, foi de 167 para 188 testes.

A validação em Windows permanece pendente.

### 9.9. Atualização da documentação

A documentação técnica foi atualizada para refletir as novas
regras de comportamento numérico.

- [Bibliotecas nativas](../features/native-libraries.md)
- [Operadores e expressões](../features/operators-and-expressions.md)
- [Variáveis e valores](../features/variables-and-values.md)
- [Referência da linguagem](../language-reference.md)
- [Testes](../testing.md)

### 9.10. Decisões e escopo da revisão

Foram preservados os helpers de validação implementados em C++,
evitando ampliar a complexidade da biblioteca nesta etapa.

A utilização futura de bibliotecas híbridas e mecanismos de
validação implementados na própria Hurtip permanece como uma
possibilidade de evolução.

As propostas relacionadas a `null`, `undefined` e declarações
de variáveis sem inicialização não fazem parte desta alteração
e deverão ser avaliadas separadamente.

### 9.11. Estado atualizado da revisão

A revisão ampliou a consistência do comportamento numérico,
a cobertura de testes e a documentação da biblioteca matemática.

As observações do colaborador contribuíram diretamente para
a identificação das inconsistências e para a ampliação dos
cenários de validação.

**Status:** implementação revisada e testes aprovados no Linux.

A validação multiplataforma, a revisão final das alterações
e a decisão de integração permanecem pendentes.

### 9.12. Estabilidade numérica da função logHypot

Durante a auditoria anterior à integração, foi identificada
uma limitação na implementação de `math.logHypot()`.

O cálculo original utilizava `std::log(std::hypot(first, second))`,
podendo produzir overflow intermediário e perda de precisão
com valores subnormais.

A implementação foi substituída por uma formulação escalonada
utilizando `std::log` e `std::log1p`.

Os comportamentos especiais de NaN, infinito e zero foram
preservados, assim como a interface pública da função.

#### Comparação dos resultados

| Argumentos | Antes | Depois |
|---|---:|---:|
| `1.7e308, 1.7e308` | inf | 710.07341048350816 |
| `1e-320, 1e-320` | -736.4807959612649 | -736.48066730069399 |
| `5e-324, 5e-324` | -744.44007192138122 | -744.09349833110127 |

#### Validação

Foram adicionados 15 casos ao teste existente de `logHypot`,
ampliando sua cobertura de 14 para 29 operações.

Após uma recompilação limpa no Linux, os 188 testes
registrados no CTest foram aprovados.

A alteração não introduziu dependências externas nem
modificou a interface pública da biblioteca matemática.

Possíveis cancelamentos numéricos próximos da hipotenusa
unitária permanecem como uma limitação de precisão.

A validação multiplataforma permanece pendente.

### 9.13. Padronização da representação numérica

Durante a validação multiplataforma, a execução no Windows
apresentou 19 testes com falha.

Entre as divergências identificadas estava a representação
de NaN como `-nan(ind)`, em vez de `nan`.

A representação numérica foi centralizada na função
`hurtip::formatNumber()`, implementada no componente `numeric`
e integrada à função `printRuntimeValue()`.

A solução estabelece uma representação textual canônica
para NaN, infinito e zeros com sinal, preservando a precisão
dos números finitos.

Não foram modificadas as operações matemáticas nem as
regras de tolerância do comparador numérico.

#### Cobertura de testes

Foi adicionado o teste `numeric_output_special_values`,
contendo 18 verificações de representação textual.

A suíte passou de 188 para 189 testes registrados.

#### Resultados da validação

| Ambiente | Aprovados | Falhas |
|---|---:|---:|
| Linux Debug | 189 | 0 |
| Linux Release | 189 | 0 |

A validação da correção no GitHub Actions, incluindo
Linux e Windows, permanece pendente.

### 9.14. Validação final e integração — 02/12/2026

Após a padronização da representação numérica, as validações
no GitHub Actions foram aprovadas em Linux e Windows na
branch `feature/math-integration`.

Para preparar a integração com a branch principal, foi
criada a branch temporária `integration/math-main`.

Durante o processo, foram identificados dois conflitos,
restritos aos arquivos `CHANGELOG.md` e `CITATION.cff`.

A resolução preservou:

- O histórico de alterações e as novas correções numéricas.
- Os metadados oficiais de citação da organização Hurtip.
- A versão pública `0.1.0-alpha.2`.
- As contribuições existentes nas duas branches.

Nenhum conflito foi identificado no código-fonte ou na
infraestrutura de testes.

#### Validação da integração

Foram realizadas compilações limpas em configurações
Debug e Release, utilizando GCC 14.2.0 e Python 3.13.5.

| Ambiente | Aprovados | Falhas | Tempo |
|---|---:|---:|---:|
| Linux Debug | 189 | 0 | 6,96 s |
| Linux Release | 189 | 0 | 6,82 s |

As duas configurações totalizaram 378 execuções de testes,
sem falhas.

A configuração Release utilizou as opções `-O3` e
`-DNDEBUG`.

Também foram verificadas a ausência de conflitos restantes,
a integridade das alterações preparadas e a ausência de
alterações não preparadas.

#### Estado consolidado da revisão

- Implementação matemática revisada.
- Comportamento numérico padronizado.
- Estabilidade numérica de `math.logHypot()` aprimorada.
- Representação textual de valores especiais padronizada.
- Cobertura de testes ampliada.
- Documentação técnica atualizada.
- Validação multiplataforma da branch matemática aprovada.
- Validação local da integração aprovada em Debug e Release.

As referências a validações pendentes nas seções anteriores
representam o estado histórico de cada etapa da revisão.

A validação multiplataforma da branch de integração e sua
incorporação definitiva à branch principal permanecem
pendentes.

A versão `0.1.0-alpha.3` permanece não publicada.
