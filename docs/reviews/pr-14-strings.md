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

## 1. Ajustes na implementação

Arquivo: `src/libraries/string.cpp`

Foram organizadas as inclusões e adicionados os cabeçalhos necessários para
utilização explícita dos recursos da biblioteca padrão do C++:

- `<cerrno>`
- `<cctype>`
- `<cmath>`
- `<cstdlib>`
- `<utility>`

### Correção de `string.slice()`

A implementação original utilizava índice final inclusivo.

Comportamento original:

```
string.slice("Hurtip", 0, 2) // "Hur"
```

A implementação foi alterada para utilizar índice final exclusivo, seguindo a
convenção de linguagens como JavaScript e Python.

Novo comportamento:

```
string.slice("Hurtip", 0, 2) // "Hu"
```

Outros exemplos:

```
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

```
string.isNumeric("1e3")          // true
string.isNumeric("3.848192e+12") // true
string.isNumeric("1e-250")       // true

string.toNumber("1e3")           // 1000
string.toNumber("3.848192e+12")  // 3848192000000
string.toNumber("1e-250")
string.toNumber("-2.5e-4")
```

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

Os testes foram registrados em `tests/CMakeLists.txt`.

## 3. Exemplo

Foi adicionado:

- `examples/string_demo.hurtip`

O exemplo demonstra os dez métodos disponibilizados pela biblioteca.

## 4. Arquivos envolvidos

Arquivos modificados:

- `src/libraries/string.cpp`
- `tests/CMakeLists.txt`

Arquivos adicionados:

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

```
cmake --build build -j$(nproc)
ctest --test-dir build --output-on-failure
```

Resultados:

- Compilação concluída sem erros.
- 81 testes registrados no CTest.
- 81 testes aprovados.
- Nenhuma falha.

Também foi executado diretamente o teste de notação científica:

```
./build/hurtip tests/import/string_tonumber_scientific_test.hurtip
```

Resultado observado:

```
true
true
true
1000
3848192000000
1.0000000000000001e-250
-0.00025000000000000001
```

## 7. Situação da revisão

As alterações descritas neste documento foram implementadas, testadas e
integradas à branch `main` do repositório Hurtip.

A implementação passou pela compilação e pela suíte de testes, com 81 testes
aprovados e nenhuma falha.

A revisão do Pull Request #14 resultou na correção de comportamentos existentes
e na ampliação da cobertura de testes da biblioteca nativa `string`.
