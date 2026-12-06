# Tomando decisões

Você já parou para pensar em quantas decisões toma durante um único dia?

Se estiver chovendo, talvez leve um guarda-chuva. Se estiver com fome, procure
algo para comer. Se a bateria do celular estiver acabando, procure um
carregador.

Em cada situação, observamos uma condição antes de decidir o que fazer.

Na programação, utilizamos um raciocínio semelhante.

## Voltando ao mercado

Lembra daquele dia em que sua mãe pediu para você comprar um suco de laranja?

> Se encontrar o suco da marca solicitada, compre. Caso contrário, procure um
> suco de outra marca.

Agora temos dois caminhos possíveis:

```text
O suco está disponível?
          |
   +------+------+
   |             |
  SIM           NÃO
   |             |
Comprar     Procurar outra
 o suco          marca
```

Executamos apenas as instruções que correspondem à situação encontrada.

Chamamos isso de estrutura condicional (_conditional statement_).

Na Hurtip, podemos representar essa decisão utilizando `if` e `else`:

```hurtip
create sucoDisponivel = true

if (sucoDisponivel) {
    view("Comprar o suco")
} else {
    view("Procurar outra marca")
}
```

| Instrução | Significado                                      |
| --------- | ------------------------------------------------ |
| `create`  | Declara uma variável.                            |
| `true`    | Representa verdadeiro.                           |
| `false`   | Representa falso.                                |
| `if`      | Executa instruções se a condição for verdadeira. |
| `else`    | Executa instruções caso a condição seja falsa.   |
| `view()`  | Apresenta informações no terminal.               |

Os valores `true` e `false` são conhecidos como valores booleanos (_boolean
values_).

Experimente alterar `sucoDisponivel` para `false` e observe o resultado.

## Comparando informações

Imagine que precisamos responder à seguinte pergunta:

> O suco custa menos de R$ 10,00?

Se custa R$ 8,00, a resposta é verdadeira. Se custa R$ 12,00, a resposta é
falsa.

Na Hurtip:

```hurtip
create preco = 8

if (preco < 10) {
    view("O suco custa menos de 10 reais")
} else {
    view("O suco custa 10 reais ou mais")
}
```

A expressão `preco < 10` representa uma comparação.

Existem diferentes operadores de comparação:

| Operador | Significado      |
| -------- | ---------------- |
| `==`     | Igual a          |
| `!=`     | Diferente de     |
| `>`      | Maior que        |
| `<`      | Menor que        |
| `>=`     | Maior ou igual a |
| `<=`     | Menor ou igual a |

Não confunda `=` com `==`. Na Hurtip, utilizamos `=` para atribuir um valor e
`==` para comparar valores.

## Como outras linguagens representam condições?

Cada linguagem possui sua própria sintaxe, ou seja, sua maneira de escrever
instruções.

Observe como podemos representar uma mesma condição:

| Linguagem  | Início da condição |
| ---------- | ------------------ |
| Python     | `if preco < 10:`   |
| JavaScript | `if (preco < 10)`  |
| C++        | `if (preco < 10)`  |
| Hurtip     | `if (preco < 10)`  |

Esses exemplos representam apenas o início da estrutura condicional.

A maneira de escrever pode mudar, mas o raciocínio permanece semelhante.

Utilizar nomes de variáveis em inglês é uma convenção amplamente adotada na
programação. Durante nosso aprendizado, utilizaremos nomes e comentários em
português para facilitar a compreensão.

## Podemos ter mais de dois caminhos?

Imagine que precisamos controlar a temperatura de um ambiente.

| Temperatura     | Aquecedor | Ventilador |
| --------------- | --------- | ---------- |
| Abaixo de 20 °C | Ligado    | Desligado  |
| De 20 a 28 °C   | Desligado | Desligado  |
| Acima de 28 °C  | Desligado | Ligado     |

Na Hurtip, podemos utilizar `else if` para verificar outra condição quando a
anterior for falsa.

```hurtip
create temperatura = 30

// Verificar a temperatura do ambiente
if (temperatura < 20) {
    view("Desligar ventilador")
    view("Ligar aquecedor")
} else if (temperatura > 28) {
    view("Desligar aquecedor")
    view("Ligar ventilador")
} else {
    view("Desligar aquecedor")
    view("Desligar ventilador")
}
```

Imagine que o aquecedor estava ligado e a temperatura aumentou.

Se apenas ligássemos o ventilador, sem desligar o aquecedor, poderíamos manter
os dois equipamentos funcionando ao mesmo tempo.

Uma instrução esquecida pode produzir um comportamento indesejado.

Neste exemplo, estamos apenas simulando as decisões. Nenhum equipamento real
está sendo controlado.

## Cuidado com os limites

Imagine que o suco custa exatamente R$ 10,00.

Observe estas duas condições:

```hurtip
preco < 10
preco <= 10
```

Qual delas permite comprar um produto que custa exatamente R$ 10,00?

| Preço    | `preco < 10` | `preco <= 10` |
| -------- | ------------ | ------------- |
| R$ 9,00  | Verdadeiro   | Verdadeiro    |
| R$ 10,00 | Falso        | Verdadeiro    |
| R$ 11,00 | Falso        | Falso         |

Acrescentamos apenas um símbolo, mas alteramos o comportamento da nossa solução.

Ao desenvolver condições, experimente testar valores próximos aos limites
estabelecidos.

## Experimente

### Desafio 01 — Controlando um elevador

Uma pessoa está no terceiro andar e solicita o elevador.

O que deveria acontecer se o elevador estivesse no primeiro, no quinto ou no
próprio terceiro andar?

Você pode começar utilizando:

```hurtip
create andarAtual = 1
create andarSolicitado = 3
```

Desenvolva as condições necessárias para decidir se o elevador deve subir,
descer ou permanecer no mesmo andar.

### Desafio 02 — Quanto posso gastar?

Imagine que você possui R$ 50,00 para realizar uma compra.

Desenvolva um programa que apresente uma mensagem diferente quando:

- O valor da compra for menor que o orçamento.
- O valor for exatamente igual ao orçamento.
- O valor ultrapassar o orçamento.

Experimente utilizar `if`, `else if` e `else`.

Teste diferentes valores e compare os resultados com suas expectativas.

## Explore com a inteligência artificial

Apresente suas condições para uma inteligência artificial:

> Estou aprendendo sobre estruturas condicionais. Analise minhas instruções,
> identifique situações que não considerei e apresente valores que possam
> revelar falhas. Ajude-me a investigar sem entregar a correção imediatamente.

Se quiser continuar praticando:

> Apresente desafios envolvendo condições e comparações. Apresente um desafio
> por vez, aguarde minha resposta e aumente a dificuldade conforme eu evoluir.
> Utilize a documentação da Hurtip como referência para os exemplos em código.

Consulte a [referência da linguagem Hurtip](../../language-reference.md) sempre
que precisar.

## Antes de continuar

Aprendemos que nossas instruções podem seguir diferentes caminhos dependendo das
informações recebidas.

| Estrutura | Comportamento                                                        |
| --------- | -------------------------------------------------------------------- |
| `if`      | Verifica uma condição.                                               |
| `else if` | Verifica outra condição quando as anteriores são falsas.             |
| `else`    | Define o que acontece quando nenhuma condição anterior é verdadeira. |

Mas será que uma única condição é sempre suficiente?

Imagine que você encontrou o suco no mercado, mas ele está vencido.

Não basta verificar se o produto está disponível. Também precisamos verificar se
está dentro da validade.

Como podemos combinar essas condições?

É isso que vamos explorar no próximo capítulo.

---

[Anterior: Entrada, processamento e saída](03-input-process-output.md) |
[Voltar ao módulo](README.md) |
[Próximo: Combinando condições lógicas](05-logical-operators.md)
