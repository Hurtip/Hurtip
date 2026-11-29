# Interpretador

A Hurtip possui um interpretador funcional desenvolvido em C++17.

O interpretador recebe arquivos com a extensão `.hurtip` e executa o código-fonte por meio de etapas responsáveis pela análise e execução do programa.

## Fluxo de execução

A arquitetura é composta por quatro etapas principais:

1. **Lexer:** realiza a análise léxica e transforma o código-fonte em tokens.
2. **Parser:** analisa a estrutura dos tokens e constrói a árvore sintática.
3. **AST:** representa a estrutura do programa.
4. **Interpreter:** percorre a árvore sintática e executa as instruções.

## Lexer

O Lexer identifica os elementos presentes no código-fonte, incluindo:

- Palavras-chave.
- Identificadores.
- Literais numéricos.
- Strings.
- Operadores.
- Delimitadores.
- Comentários.

Também reconhece números inteiros, decimais e literais em notação científica.

Exemplos:

```hurtip
create integer = 10
create decimal = 1.5
create scientific = 1e+3
```

O reconhecimento de notação científica contempla os indicadores `e` e `E`, com expoentes positivos e negativos.

Expoentes sem dígitos válidos são identificados como erros léxicos.

## Parser

O Parser analisa os tokens produzidos pelo Lexer e verifica se a sequência corresponde à estrutura gramatical esperada pela linguagem.

Quando a estrutura é válida, constrói a representação sintática utilizada pelo interpretador.

## AST

A Abstract Syntax Tree (AST) representa as instruções e expressões do programa em uma estrutura hierárquica.

Essa representação permite separar a análise sintática da execução.

## Interpreter

O Interpreter percorre a AST e executa as instruções reconhecidas pelo Parser.

Sua implementação contempla variáveis, expressões, estruturas de controle, funções, arrays, módulos e chamadas de funções nativas.

## Arquivos de entrada

Os programas Hurtip utilizam a extensão `.hurtip`.

Exemplo:

```hurtip
create language = "Hurtip"

view("Hello,", language)
```

## Documentação relacionada

- [Arquitetura](../architecture.md)
- [Referência da linguagem](../language-reference.md)
- [Diagnósticos](../diagnostics.md)
