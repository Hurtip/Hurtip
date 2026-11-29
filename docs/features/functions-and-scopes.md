# Funções e escopos

A Hurtip permite declarar funções, receber parâmetros, retornar valores e organizar a execução por meio de ambientes.

## Declaração de funções

A palavra-chave `function` permite declarar funções.

```hurtip
function greet()
{
    view("Hello, Hurtip!")
}

greet()
```

## Parâmetros e retorno

As funções podem receber parâmetros e retornar valores com `return`.

```hurtip
function sum(a, b)
{
    return a + b
}

view(sum(10, 20))
```

## Chamadas entre funções

Uma função pode chamar outras funções.

```hurtip
function sum(a, b)
{
    return a + b
}

function calculate()
{
    create result = sum(10, 20)
    view(result)

    return result
}

function main()
{
    create value = calculate()
    view(value)
}

main()
```

## Recursividade

Uma função pode chamar a si mesma.

```hurtip
function factorial(n)
{
    if (n <= 1) {
        return 1
    }

    return n * factorial(n - 1)
}

view(factorial(5))
```

Resultado:

```text
120
```

## Sistema de escopos

A Hurtip utiliza ambientes para armazenar variáveis e controlar sua visibilidade.

Atualmente, o sistema oferece:

- Ambiente global.
- Ambientes locais de funções.
- Ambientes próprios para blocos.
- Busca de variáveis nos ambientes ancestrais.
- Atualização de variáveis existentes em ambientes superiores.
- Restauração do ambiente anterior após a execução de blocos.
- Isolamento de variáveis locais entre chamadas de funções.
- Ambientes persistentes associados aos módulos carregados.

Exemplo:

```hurtip
create number = 10

if (true) {
    create number = 20
    view(number)
}

view(number)
```

Resultado:

```text
20
10
```

**Limitação conhecida:** closures e captura de ambientes léxicos ainda não foram implementados. O sistema de escopos das funções também não oferece todos os recursos de um modelo lexical completo.

## Documentação relacionada

- [Sistema de módulos](../modules.md)
- [Arquitetura](../architecture.md)
- [Referência da linguagem](../language-reference.md)
- [Estruturas de controle](control-flow.md)
