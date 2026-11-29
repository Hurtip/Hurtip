# Revisão do Pull Request #14 — Biblioteca String

**Última atualização:** 29/11/2026

## Colaboradores

- Implementação: João
- Colaboração: J9OOOO

## Contexto

Este documento registra as alterações realizadas durante a revisão do Pull
Request #14, responsável pela implementação da biblioteca nativa `string` na
linguagem Hurtip.

O objetivo é validar a implementação, corrigir comportamentos identificados
durante os testes e garantir consistência com as convenções adotadas pela
linguagem.

Durante a evolução da implementação, o tratamento numérico também foi ampliado
para oferecer suporte à notação científica, tanto nas conversões da biblioteca
`string` quanto nos literais numéricos reconhecidos diretamente pelo Lexer.

## 1. Ajustes na implementação

Arquivo: `src/libraries/string.cpp`

Foram organizadas as inclusões e adicionados os cabeçalhos necessários para
utilização explícita dos recursos da biblioteca padrão do C++:

- `<cctype>`
- `<cmath>`
- `<utility>`

A implementação também passou a utilizar o parser numérico compartilhado da
Hurtip, evitando duplicação de lógica de validação e conversão numérica.

### Correção de `string.slice()`

A implementação original utilizava índice final inclusivo.

Comportamento original:

```hurtip
string.slice("Hurtip", 0, 2) // "Hur"
```

A implementação foi alterada para utilizar índice final exclusivo, seguindo a
convenção de linguagens como JavaScript e Python.

Novo comportamento:

```hurtip
string.slice("Hurtip", 0, 2) // "Hu"
```

Outros exemplos:

```hurtip
string.slice("Hurtip", 2, 4) // "rt"
string.slice("Hurtip", 0, 6) // "Hurtip"
string.slice("", 0, 0)       // ""
```

### Validação dos índices

Foram realizados os seguintes ajustes:

- Validação de índices não negativos e inteiros.
- Rejeição de valores não finitos.
- Permissão para utilizar o tamanho da string como índice final.
- Validação de intervalos em que o índice inicial não ultrapassa o final.
- Tratamento adequado de strings vazias.

### Conversão numérica

Foram adicionadas validações para `isNumeric()` e `toNumber()`:

- Rejeição de strings vazias.
- Rejeição de espaços no início ou no final.
- Rejeição de valores inválidos.
- Rejeição de `NaN` e infinito.
- Rejeição de notação hexadecimal.
- Suporte à notação científica, utilizando `e` ou `E`.
- Suporte a expoentes positivos e negativos.
- Rejeição de expoentes incompletos ou malformados.
- Tratamento de valores fora do intervalo representável.

`isNumeric()` verifica se a string apresenta uma estrutura numérica válida.
Portanto, uma expressão como `"1e9999"` pode ser reconhecida sintaticamente,
mesmo que seu valor esteja fora do intervalo representável.

`toNumber()` realiza a conversão efetiva e lança um erro quando o valor não pode
ser representado corretamente.

Exemplos:

```hurtip
string.isNumeric("1e3")          // true
string.isNumeric("3.848192e+12") // true
string.isNumeric("1e-250")       // true

string.toNumber("1e3")           // 1000
string.toNumber("3.848192e+12")  // 3848192000000
string.toNumber("1e-250")
string.toNumber("-2.5e-4")
```

### Parser numérico compartilhado

Foi criada uma implementação centralizada para validação e conversão de números,
utilizada pela biblioteca `string` e pelo interpretador.

Arquivos adicionados:

- `include/hurtip/numeric.hpp`
- `src/numeric.cpp`

A implementação disponibiliza:

- `isValidNumber()`: verifica se uma string possui uma estrutura numérica
  válida.
- `parseNumber()`: realiza a conversão para `double`.

A conversão utiliza `std::from_chars`, com `std::chars_format::general`,
evitando dependência de configurações regionais durante o processamento
numérico.

Também foram adicionados tratamentos para sinais positivos, valores inválidos e
números fora do intervalo representável.

### Suporte à notação científica nos literais

O suporte à notação científica foi estendido para os próprios literais numéricos
da linguagem Hurtip.

O Lexer passou a reconhecer expoentes utilizando `e` ou `E`, com sinais
positivos ou negativos.

Exemplos:

```hurtip
view(1e+1)
view(1E-2)
view(1e-250)
view(3.848192e+12)
view(1e3)
view(2.5E+4)
view(1.25e-3)
```

O Lexer também verifica a estrutura do expoente e rejeita notações científicas
incompletas ou malformadas.

O interpretador passou a utilizar `parseNumber()` para converter os tokens
numéricos, compartilhando a mesma lógica de conversão utilizada pela biblioteca
`string`.

## 2. Testes automatizados

Foram adicionados testes para verificar os métodos da biblioteca e seus casos
extremos.

A cobertura inclui:

- Importação da biblioteca.
- Busca com `indexOf()` e `lastIndexOf()`.
- Extração com `slice()`.
- Acesso com `charAt()`.
- Comprimento com `length()`.
- Busca de conteúdo com `includes()`.
- Verificação de prefixo com `startsWith()`.
- Inversão com `reverse()`.
- Validação numérica com `isNumeric()`.
- Conversão com `toNumber()`.
- Reconhecimento e conversão de notação científica.

Também foram adicionados testes para argumentos ausentes, tipos inválidos,
índices negativos, fracionários e fora dos limites, intervalos inválidos,
strings vazias e conversões numéricas inválidas.

Os testes de notação científica verificam formatos como `1e3`, `1E+3`,
`3.848192e+12`, `1e-250` e `-2.5e-4`.

Também são verificados casos de overflow, hexadecimal, `NaN`, infinito e
entradas inválidas.

Foi adicionado um teste específico para verificar literais numéricos em notação
científica diretamente na linguagem:

- `tests/import/scientific_literals.hurtip`

Esse teste verifica diferentes combinações de expoentes, incluindo valores
positivos, negativos, sinais explícitos e números muito pequenos.

Os testes foram registrados em `tests/CMakeLists.txt`.

## 3. Exemplo

Foi adicionado:

- `examples/string_demo.hurtip`

O exemplo demonstra os dez métodos disponibilizados pela biblioteca.

## 4. Arquivos envolvidos

Arquivos modificados:

- `CMakeLists.txt`
- `src/libraries/string.cpp`
- `src/lexer/lexer.cpp`
- `src/interpreter/interpreter_expressions.cpp`
- `tests/CMakeLists.txt`

Arquivos adicionados:

- `include/hurtip/numeric.hpp`
- `src/numeric.cpp`
- `examples/string_demo.hurtip`
- `tests/import/string_charat_fractional_test.hurtip`
- `tests/import/string_charat_invalid_type_test.hurtip`
- `tests/import/string_charat_missing_argument_test.hurtip`
- `tests/import/string_charat_negative_test.hurtip`
- `tests/import/string_charat_out_of_range_test.hurtip`
- `tests/import/string_charat_test.hurtip`
- `tests/import/string_contains_test.hurtip`
- `tests/import/string_import_test.hurtip`
- `tests/import/string_isnumeric_test.hurtip`
- `tests/import/string_length_test.hurtip`
- `tests/import/string_reverse_test.hurtip`
- `tests/import/string_search_test.hurtip`
- `tests/import/string_slice_fractional_test.hurtip`
- `tests/import/string_slice_invalid_range_test.hurtip`
- `tests/import/string_slice_negative_test.hurtip`
- `tests/import/string_slice_out_of_range_test.hurtip`
- `tests/import/string_slice_test.hurtip`
- `tests/import/string_tonumber_empty_test.hurtip`
- `tests/import/string_tonumber_inf_test.hurtip`
- `tests/import/string_tonumber_invalid_test.hurtip`
- `tests/import/string_tonumber_nan_test.hurtip`
- `tests/import/string_tonumber_overflow_test.hurtip`
- `tests/import/string_tonumber_space_test.hurtip`
- `tests/import/string_tonumber_hex_test.hurtip`
- `tests/import/string_tonumber_scientific_test.hurtip`
- `tests/import/string_tonumber_test.hurtip`
- `tests/import/string_tonumber_trailing_space_test.hurtip`
- `tests/import/scientific_literals.hurtip`

## 5. Limitação conhecida

As operações atuais de string trabalham com bytes, utilizando as operações de
`std::string` do C++.

Isso significa que funções como `length()`, `charAt()`, `slice()` e `reverse()`
não operam sobre caracteres Unicode completos. Caracteres UTF-8 multibyte podem
ocupar mais de uma posição e algumas operações podem produzir sequências UTF-8
inválidas.

O comportamento Unicode deverá ser definido em uma especificação futura da
linguagem.

## 6. Validação

Foram executadas as seguintes verificações:

```bash
cmake -S . -B build
cmake --build build -j2
ctest --test-dir build --output-on-failure
```

Resultados:

- Configuração do projeto concluída sem erros.
- Compilação concluída sem erros.
- 82 testes registrados no CTest.
- 82 testes aprovados.
- Nenhuma falha.

Também foram executados diretamente os testes de conversão e de literais em
notação científica.

Teste da biblioteca `string`:

```bash
./build/hurtip tests/import/string_tonumber_scientific_test.hurtip
```

Resultado observado:

```text
true
true
true
1000
3848192000000
1.0000000000000001e-250
-0.00025000000000000001
```

Teste de literais numéricos:

```bash
./build/hurtip tests/import/scientific_literals.hurtip
```

Resultado observado:

```text
10
0.01
1.0000000000000001e-250
3848192000000
1000
25000
0.00125
```

## 7. Situação da revisão

As alterações descritas neste documento foram implementadas, testadas e
integradas à branch `main` do repositório Hurtip.

A implementação passou pela compilação e pela suíte de testes, com 82 testes
aprovados e nenhuma falha.

A revisão do Pull Request #14 resultou na correção de comportamentos existentes
e na ampliação da cobertura de testes da biblioteca nativa `string`.

Posteriormente, o tratamento numérico foi centralizado em um parser
compartilhado e o suporte à notação científica foi estendido aos literais
numéricos reconhecidos diretamente pela linguagem Hurtip.
