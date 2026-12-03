# Arquitetura

A Hurtip está sendo desenvolvida em C++17 e utiliza uma arquitetura dividida em
etapas.

## Fluxo de execução

```text
Arquivo .hurtip
      |
      v
    Lexer
      |
      v
    Tokens
      |
      v
    Parser
      |
      v
     AST
      |
      v
  Interpreter
      |
      v
   Execução
```

## Lexer — análise léxica

O Lexer lê o código-fonte e identifica os elementos da linguagem, transformando
o texto em uma sequência de tokens.

Por exemplo:

```hurtip
create name = "Hurtip"
```

Gera tokens que representam a palavra reservada `create`, o identificador
`name`, o operador de atribuição e o texto.

### Tokens reconhecidos

- Palavras reservadas: `create`, `true`, `false`, `if`, `else`, `while`,
  `function`, `return`, `load`, `import`, `as`, `break`, `continue`, `and`,
  `or`, `not`.
- Identificadores.
- Strings e números.
- Valores booleanos.
- Operadores de atribuição, aritméticos e de comparação.
- Delimitadores.
- Quebras de linha e fim de arquivo.
- Instruções de controle de fluxo.

O Lexer também reconhece comentários iniciados por `//` e números inteiros,
decimais e escritos em notação científica.

A notação científica aceita as letras `e` e `E`, com expoentes positivos ou
negativos.

Exemplos:

```hurtip
view(1e+1)
view(1E-2)
view(1e-250)
view(3.848192e+12)
```

Expoentes com formato inválido são rejeitados durante a análise léxica.

### Rastreamento de posição

Cada token armazena informações sobre sua localização:

- `line`: linha em que o token começa.
- `column`: coluna em que o token começa.

Essas informações auxiliam na apresentação de diagnósticos.

## Parser — análise sintática

O Parser recebe os tokens, verifica se seguem as regras gramaticais e constrói a
AST (_Abstract Syntax Tree_).

Atualmente, possui suporte para:

- Declarações e atribuições.
- Valores literais e referências a variáveis.
- Chamadas e declarações de funções.
- Parâmetros e retornos.
- Carregamento de módulos e importação de bibliotecas.
- Aliases com `as`.
- Expressões aritméticas, unárias e agrupadas.
- Operadores de comparação e lógicos.
- Precedência de operadores.
- Estruturas condicionais e blocos.
- Loops `while`.
- Instruções `break` e `continue`.
- Arrays literais, inclusive vazios.
- Acesso por índice e acesso encadeado.
- Atribuição a elementos indexados.

O Parser possui mecanismos de diagnóstico para identificar estruturas sintáticas
inválidas.

## AST — árvore sintática abstrata

A AST representa a estrutura do código de maneira organizada.

Atualmente, existem estruturas para representar:

- Declarações de variáveis.
- Atribuições.
- Expressões e valores literais.
- Referências a variáveis.
- Expressões binárias e unárias.
- Chamadas de funções.
- Acesso a membros.
- Arrays literais (`ArrayExpression`).
- Acesso a índices (`IndexExpression`).
- Declarações de funções.
- Instruções de retorno.
- Carregamento de módulos.
- Importação de bibliotecas.
- Decisões condicionais.
- Blocos de código.
- Loops.
- Interrupção e continuação de loops.

## Interpreter — interpretador

O interpretador percorre as estruturas produzidas pelo Parser e executa as
instruções.

Atualmente, ele consegue:

- Criar, armazenar, recuperar e atualizar variáveis.
- Trabalhar com strings, números e booleanos.
- Avaliar expressões matemáticas, comparações e lógica.
- Executar operações com curto-circuito.
- Criar e manipular arrays.
- Validar acessos por índice.
- Executar as funções internas `view()`, `write()` e `read()`.
- Realizar entrada e saída de dados pelos fluxos padrão.
- Executar funções, parâmetros e retornos.
- Executar funções recursivas.
- Controlar ambientes e escopos.
- Executar condicionais e loops.
- Interpretar `break` e `continue`.
- Carregar módulos e acessar funções por namespace.
- Manter ambientes persistentes associados aos módulos.
- Resolver dependências e detectar ciclos.
- Restaurar o contexto após falhas de carregamento.
- Importar e executar funções de bibliotecas nativas.
- Identificar variáveis não declaradas.
- Informar a localização de determinados erros de execução.
- Converter literais numéricos utilizando o parser numérico compartilhado.
- Interpretar números inteiros, decimais e valores em notação científica.

### Resolução de chamadas de funções

O método `Interpreter::executeCall()` resolve chamadas não
qualificadas utilizando os registros existentes de funções.

A ordem de resolução é:

1. Registro de funções do namespace atual, quando aplicável.
2. Registro de funções globais.
3. Funções internas da linguagem.
4. Erro de função não encontrada.

As funções internas são selecionadas somente quando nenhuma função
personalizada correspondente é encontrada.

Após a seleção, erros de argumentos ou de execução não provocam
fallback para outra função.

Chamadas qualificadas preservam os mecanismos existentes de
resolução de módulos e bibliotecas nativas.

A implementação reutiliza a arquitetura existente, sem alterações
no lexer, parser, AST, tipos de dados ou registros de funções.

### Entrada e saída de dados

As funções internas de Console I/O são executadas pelo método
`Interpreter::executeCall()`, respeitando a ordem de resolução
de chamadas de funções.

A implementação está localizada em
`src/interpreter/interpreter_expressions.cpp`.

As responsabilidades são distribuídas da seguinte maneira:

- `view()`: saída de valores com quebra de linha.
- `write()`: saída de valores sem quebra de linha e com flush.
- `read()`: leitura de uma linha pela entrada padrão.
- `printRuntimeValue()`: formatação compartilhada dos valores.

A saída utiliza `std::cout`, enquanto a entrada utiliza
`std::getline()` com `std::cin`.

O argumento opcional de `read()` é avaliado uma única vez.
O flush da saída é realizado antes do início da leitura.

A implementação reutiliza o tipo `RuntimeValue` e o componente
numérico compartilhado para a formatação dos valores.

Não foram necessárias alterações no lexer, parser, AST ou
sistema de tipos.

Nesta etapa, a entrada permanece síncrona e bloqueante.
Uma futura abstração dos fluxos poderá reduzir o acoplamento
entre o interpretador e o terminal.

Consulte [Entrada e saída de dados](features/console-io.md).

## Componente numérico compartilhado

A Hurtip possui um componente numérico compartilhado, implementado em
`include/hurtip/numeric.hpp` e `src/numeric/numeric.cpp`.

Ele centraliza a validação, a conversão e a formatação de valores
numéricos, evitando implementações diferentes entre os componentes
da linguagem.

As principais funções são:

- `isValidNumber`: verifica se uma representação textual segue a sintaxe
  numérica aceita.
- `parseNumber`: converte uma representação textual válida para `double`.
- `formatNumber`: converte um valor `double` para sua representação textual.

A implementação utiliza `std::from_chars` com `std::chars_format::general`,
permitindo conversões independentes da configuração regional.

Esse parser é utilizado pela biblioteca `string` e pelo interpretador para
converter literais numéricos.

A conversão também identifica valores fora do intervalo representável, gerando
erros específicos em vez de aceitar silenciosamente resultados inválidos.

A função `formatNumber` é utilizada pelo interpretador na exibição
de valores numéricos, incluindo elementos de arrays.

Ela padroniza NaN, infinitos e zeros com sinal, utilizando
`max_digits10` e a configuração regional clássica para números
finitos.

A formatação não modifica os valores internos nem interfere
nas operações matemáticas.

## Representação dos valores

O interpretador utiliza `std::variant` para representar valores em tempo de
execução.

```cpp
using RuntimeValue = std::variant<
    std::string,
    double,
    bool,
    std::shared_ptr<ArrayValue>
>;

struct ArrayValue
{
    std::vector<RuntimeValue> elements;
};
```

A estrutura `ArrayValue` utiliza `std::vector` para armazenar elementos e
`std::shared_ptr` para representar arrays como valores do runtime.

Os valores numéricos, incluindo aqueles escritos em notação científica, são
representados internamente como `double`.

## Tecnologias

| Tecnologia | Utilização                 |
| ---------- | -------------------------- |
| C++17      | Implementação da linguagem |
| CMake      | Configuração e compilação  |
| GCC / G++  | Compilador                 |
| CTest      | Testes automatizados       |
| Git        | Controle de versão         |

A escolha do C++ permite explorar estruturas de dados, gerenciamento de memória
e desempenho, além de oferecer uma base para futuras experiências com
compiladores e sistemas embarcados.
