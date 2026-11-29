# Estruturas de controle

A Hurtip oferece estruturas condicionais e de repetição para controlar o fluxo de execução dos programas.

## Condicionais

A linguagem oferece `if` e `else`.

```hurtip
create age = 24

if (age >= 18) {
    view("Maior de idade")
} else {
    view("Menor de idade")
}
```

Também são suportadas decisões aninhadas e estruturas `if` sem `else`.

## Blocos de código

As instruções podem ser agrupadas utilizando chaves `{}`.

A abertura do bloco pode ficar na mesma linha da declaração ou na linha seguinte.

```hurtip
if (true)
{
    view("Bloco executado")
}
```

Cada bloco possui seu próprio ambiente de variáveis, permitindo isolamento de declarações locais.

## Repetição com while

A estrutura `while` executa um bloco enquanto sua condição permanecer verdadeira.

```hurtip
create counter = 0

while (counter < 5) {
    view(counter)
    counter = counter + 1
}
```

## Loop for

A estrutura `for` permite executar um bloco de código com inicialização, condição e incremento definidos em seu cabeçalho.

```hurtip
for (create i = 0; i < 5; i++) {
    view(i)
}
```

O cabeçalho possui três partes:

- **Inicialização:** executada antes da primeira iteração.
- **Condição:** determina se o loop deve continuar.
- **Incremento:** executado ao final de cada iteração.

## Controle de loops

- `break`: encerra o loop em que está inserido.
- `continue`: interrompe a iteração atual e passa para a próxima.

Exemplo:

```hurtip
create counter = 0

while (counter < 5) {
    counter = counter + 1

    if (counter == 3) {
        continue
    }

    view(counter)
}
```

## Loops aninhados

É possível utilizar loops dentro de outros loops.

O comportamento de `break` em loops aninhados foi testado para garantir que a interrupção do loop interno não encerre automaticamente o loop externo.

## Estado dos recursos de controle

| Recurso | Estado |
|---|---|
| `if` | Implementado |
| `else` | Implementado |
| Decisões aninhadas | Implementadas |
| Blocos de código | Implementados |
| Escopo próprio para blocos de controle | Implementado |
| `while` | Implementado |
| `break` | Implementado |
| `continue` | Implementado |
| Loops aninhados | Implementados |
| `for` | Implementado |

## Documentação relacionada

- [Referência da linguagem](../language-reference.md)
- [Variáveis e valores](variables-and-values.md)
- [Funções e escopos](functions-and-scopes.md)
- [Testes automatizados](../testing.md)
