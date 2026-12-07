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

### Vamos entender o código?

- `create temperatura = 30` — Crie uma variável chamada temperatura com o
  valor 30.
- `if (temperatura < 20)` — Se a temperatura for menor que 20, mostre "Desligar
  ventilador" e "Ligar aquecedor".
- `else if (temperatura > 28)` — Senão, se a temperatura for maior que 28,
  mostre "Desligar aquecedor" e "Ligar ventilador".
- `else` — Caso nenhuma das condições anteriores seja verdadeira, mostre
  "Desligar aquecedor" e "Desligar ventilador".

### Como lembrar desses símbolos?

Imagine dois amigos da turma: um baixinho e um jogador de basquete.

- `<` — Menor que. A ponta aponta para a esquerda. Lembre-se do baixinho da
  turma.
- `>` — Maior que. A ponta aponta para a direita. Lembre-se do jogador de
  basquete.

Para lembrar o significado: esquerda é o baixinho, direita é o jogador alto.

```text
5 < 10  →  5 é menor que 10.
10 > 5  →  10 é maior que 5.
```

Outra dica: o lado aberto do símbolo sempre fica virado para o número maior.
Como a temperatura é 30, o programa mostra:

## E se esquecermos uma instrução?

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

<!-- discovery:logic-decisions-01 -->

## Vamos testar o que aprendemos?

Escolha a alternativa que você acredita estar correta.

### 01 — Tomando decisões

Na programação, podemos escolher diferentes caminhos dependendo de uma condição?

- [ ] Sim, podemos decidir quais instruções executar.
- [ ] Não, precisamos executar sempre as mesmas instruções.

### 02 — Verdadeiro ou falso?

Qual valor representa verdadeiro na programação?

- [ ] `false`
- [ ] `true`

### 03 — Entendendo o `if`

Utilizamos `if` para executar instruções quando uma condição é verdadeira.

Qual palavra em português representa `if`?

- [ ] Senão.
- [ ] Se.
- [ ] Repetir.

### 04 — Entendendo o `else`

Se a condição do `if` for falsa, qual estrutura podemos utilizar para seguir
outro caminho?

- [ ] `create`
- [ ] `view()`
- [ ] `else`

### 05 — Comparando valores

Qual símbolo representa "menor que"?

- [ ] `>`
- [ ] `<`
- [ ] `==`

### 06 — Comparando preços

Um suco custa R$ 8,00.

A comparação `8 < 10` é verdadeira ou falsa?

- [ ] Verdadeira (`true`).
- [ ] Falsa (`false`).

### 07 — Guardar ou comparar?

Na Hurtip, utilizamos `=` para guardar um valor.

Qual operador utilizamos para verificar se dois valores são iguais?

- [ ] `==`
- [ ] `=`
- [ ] `!=`

### 08 — Mais de dois caminhos

Quando precisamos verificar outra condição porque a anterior foi falsa, podemos
utilizar:

- [ ] `create`
- [ ] `else if`
- [ ] `view()`

### 09 — Prestando atenção aos limites

Queremos comprar um suco que custa até R$ 10,00, incluindo o valor de R$ 10,00.

Qual comparação representa essa condição?

- [ ] `preco < 10`
- [ ] `preco <= 10`

### 10 — Pensando como um programador

Esquecemos de desligar o aquecedor antes de ligar o ventilador.

Uma instrução esquecida pode gerar um bug, mesmo quando o código está escrito
corretamente?

- [ ] Sim, também podemos cometer erros de lógica.
- [ ] Não, basta escrever o código corretamente.

Conseguiu responder? Perceba quantos conceitos de programação você já conhece!

Se alguma pergunta trouxe dúvidas, experimente revisitar o conteúdo. Aprenda no
seu ritmo.

> Envie para a IA e pergunte se você acertou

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
