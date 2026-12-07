# Combinando condições lógicas

Imagine que você deseja desenvolver um sistema para controlar o acesso a uma
sala onde existem equipamentos importantes.

Inicialmente, podemos utilizar um cartão de identificação. Se o cartão estiver
autorizado, permitimos a entrada.

Mas e se alguém encontrar um cartão perdido?

Podemos acrescentar uma nova condição: solicitar uma senha.

Agora precisamos combinar duas condições antes de tomar uma decisão. É aqui que
entram os operadores lógicos.

## Antes de escrever nosso código

Cada linguagem de programação possui sua própria sintaxe, ou seja, sua maneira
de escrever instruções.

Observe como podemos criar uma variável e representar operadores lógicos em
diferentes linguagens:

| Linguagem  | Variável            | E     | OU     | NÃO   |
| ---------- | ------------------- | ----- | ------ | ----- |
| Python     | `idade = 25`        | `and` | `or`   | `not` |
| JavaScript | `let idade = 25;`   | `&&`  | `\|\|` | `!`   |
| C++        | `int idade = 25;`   | `&&`  | `\|\|` | `!`   |
| Hurtip     | `create idade = 25` | `and` | `or`   | `not` |

A maneira de escrever muda, mas o raciocínio permanece semelhante.

Na Hurtip, utilizamos `create` para declarar uma variável.

Utilizar nomes de variáveis e funções em inglês é uma convenção amplamente
adotada na programação. Entretanto, utilizaremos nomes e comentários em
português durante nossos primeiros exemplos para facilitar a compreensão.

Não precisamos aprender todas essas linguagens agora. Compreender a lógica nos
permite aplicar nosso conhecimento em diferentes linguagens.

## Quando duas condições precisam ser verdadeiras — AND

Vamos recuperar nosso sistema de segurança.

> Permitir a entrada somente quando o cartão estiver autorizado e a senha
> estiver correta.

O operador `and` significa **E**. Todas as condições combinadas precisam ser
verdadeiras.

| Cartão autorizado | Senha correta | Permitir entrada |
| ----------------- | ------------- | ---------------- |
| Sim               | Sim           | Sim              |
| Sim               | Não           | Não              |
| Não               | Sim           | Não              |
| Não               | Não           | Não              |

Essa representação é conhecida como tabela-verdade. Ela nos permite investigar
as possíveis combinações de condições.

### E se esquecermos alguma condição?

Imagine que definimos apenas duas situações:

- Cartão autorizado e senha correta: permitir entrada.
- Cartão autorizado e senha incorreta: negar entrada.

Mas e se o cartão não estiver autorizado e a senha estiver correta? O que o
programa deveria fazer?

Ao esquecer detalhes importantes, podemos deixar situações sem uma resposta
definida.

É assim que muitos bugs surgem: esquecemos de considerar alguma situação e o
programa acaba se comportando de uma maneira que não esperávamos.

Por isso, antes de escrever código, é importante pensar nas diferentes situações
que podem acontecer.

## Colocando a lógica em prática

Na Hurtip:

```hurtip
create cartaoAutorizado = true
create senhaCorreta = true

// Verificar as duas condições
if (cartaoAutorizado and senhaCorreta) {
    view("Acesso permitido")
} else {
    view("Acesso negado")
}
```

Algumas instruções que estamos utilizando:

- `create`: cria uma variável.
- `true` e `false`: representam verdadeiro e falso.
- `if`: verifica uma condição.
- `else`: define o que acontece caso a condição seja falsa.
- `view()`: apresenta informações no terminal.
- `//`: permite escrever comentários sem interferir na execução.

Experimente alterar `senhaCorreta` para `false`. Antes de executar, tente prever
o resultado.

## Quando pelo menos uma condição é suficiente — OR

Lembra da história do mercado?

Imagine que sua mãe autorizou a compra de um suco de laranja ou da própria
fruta.

Não precisamos encontrar os dois produtos. Basta encontrar pelo menos um deles.

O operador `or` significa **OU**.

| Tem suco | Tem laranja | Existe uma opção |
| -------- | ----------- | ---------------- |
| Sim      | Sim         | Sim              |
| Sim      | Não         | Sim              |
| Não      | Sim         | Sim              |
| Não      | Não         | Não              |

Na Hurtip:

```hurtip
create temSuco = false
create temLaranja = true

// Verificar se existe alguma opção
if (temSuco or temLaranja) {
    view("Existe uma opção de compra")
} else {
    view("Procurar em outro mercado")
}
```

Mesmo quando encontramos os dois produtos, a condição continua verdadeira.

O operador `or` não determina qual produto devemos escolher. Para isso,
precisaríamos estabelecer uma regra de prioridade.

## Quando queremos verificar o contrário — NOT

Imagine que nosso sistema permite bloquear cartões perdidos.

Precisamos verificar se o cartão **não** está bloqueado.

O operador `not` significa **NÃO** e inverte o valor de uma condição.

| Cartão bloqueado | NÃO cartão bloqueado |
| ---------------- | -------------------- |
| Sim              | Não                  |
| Não              | Sim                  |

Na Hurtip:

```hurtip
create cartaoBloqueado = false

// Inverter o valor da condição
if (not cartaoBloqueado) {
    view("Continuar verificando a autorização")
} else {
    view("Acesso negado")
}
```

O cartão não estar bloqueado não significa que o acesso está autorizado. Ainda
precisamos verificar as demais condições.

<!-- discovery:logic-operators-01 -->

## Podemos combinar operadores?

Vamos melhorar nosso sistema de segurança.

Agora precisamos verificar se o cartão está autorizado, a senha está correta e o
cartão não está bloqueado.

```hurtip
create cartaoAutorizado = true
create senhaCorreta = true
create cartaoBloqueado = false

// Combinar as condições de acesso
if (cartaoAutorizado and senhaCorreta and not cartaoBloqueado) {
    view("Acesso permitido")
} else {
    view("Acesso negado")
}
```

Imagine que alguém encontrou um cartão perdido e conhece a senha.

Se o cartão estiver bloqueado, o acesso será negado.

Mas e se substituíssemos um operador `and` por `or`?

Uma pequena alteração poderia comprometer a segurança do sistema.

Experimente modificar as condições e investigar os resultados.

Lembre-se de que estamos simulando regras de acesso. Um sistema real precisaria
de outros mecanismos de proteção.

## Começando a pensar como um programador

Imagine que precisamos comprar alguns sucos no supermercado.

Antes de comprar, precisamos verificar algumas informações:

- Qual marca estamos procurando?
- O suco está dentro da validade?
- Está disponível?
- Quanto custa?
- Quantos sucos precisamos levar?

Antes de escrever qualquer código, precisamos pensar:

**Quais dessas informações precisamos guardar para utilizar depois?**

## Imagine algumas caixas

Imagine que temos várias caixas vazias e que podemos guardar uma informação em
cada uma delas.

Para não esquecermos o que guardamos, vamos dar um nome para cada caixa.

| Nome da caixa      | Informação guardada |
| ------------------ | ------------------- |
| `marca`            | "Marca A"           |
| `dentroDaValidade` | Verdadeiro          |
| `disponivel`       | Verdadeiro          |
| `preco`            | 8                   |
| `quantidade`       | 3                   |

Agora temos informações que podemos consultar e utilizar para tomar decisões.

Na programação, podemos imaginar essas caixas como **variáveis**.

## Vamos criar nossas variáveis?

Na Hurtip:

```hurtip
create marca = "Marca A"
create dentroDaValidade = true
create disponivel = true
create preco = 8
create quantidade = 3
```

Observe que cada variável possui um nome e guarda uma informação.

Mas por que guardamos essas informações?

- A marca será utilizada para verificar se encontramos o suco que procuramos.
- A validade será utilizada para verificar se podemos consumir o suco.
- A disponibilidade será utilizada para saber se podemos comprá-lo.
- O preço e a quantidade serão utilizados para calcular quanto vamos gastar.

## Antes de escrever código, faça perguntas

Sempre que encontrar um problema, tente responder:

1. O que preciso resolver?
2. Quais informações preciso conhecer?
3. Quais informações preciso guardar?
4. Como vou utilizar essas informações?
5. Quais decisões preciso tomar?

## Vamos colocar esse pensamento em prática?

Utilizando nosso exemplo do supermercado, vamos responder às seguintes
perguntas:

**1. O que preciso resolver?**

Comprar a quantidade de sucos solicitada, respeitando as condições da compra.

**2. Quais informações preciso conhecer?**

A marca, a validade, a disponibilidade, o preço e a quantidade de sucos que
precisamos levar.

**3. Quais informações preciso guardar?**

Precisamos criar variáveis para guardar:

- `marca`: a marca do suco encontrado.
- `dentroDaValidade`: se o suco está dentro da validade.
- `disponivel`: se há sucos suficientes para a compra.
- `preco`: quanto custa cada suco.
- `quantidade`: quantos sucos precisamos levar.

**4. Como vou utilizar essas informações?**

Vamos verificar se a marca é aceita, se o suco está dentro da validade e se está
disponível.

Também podemos utilizar o preço e a quantidade para calcular quanto vamos
gastar.

**5. Quais decisões preciso tomar?**

- Se todas as condições forem atendidas, comprar os sucos.
- Se alguma condição não for atendida, procurar outra opção.

Perceba que, antes mesmo de escrever o código, já conseguimos organizar boa
parte da nossa solução.

Programar começa com o pensamento, não com o código.

## Guarde apenas o que for necessário

Não precisamos criar variáveis para tudo. Precisamos identificar quais
informações serão úteis para resolver nosso problema.

Esse é um dos primeiros passos para começar a pensar como um programador.

### Explore com a inteligência artificial

Escolha uma das sugestões abaixo para continuar aprendendo.

**Praticando operadores lógicos**

> Estou aprendendo operadores lógicos. Apresente situações do cotidiano em que
> eu precise utilizar `and`, `or` e `not`. Aguarde minhas respostas antes de
> explicar a solução.

**Aprendendo a identificar informações**

> Apresente um problema simples do cotidiano e me ajude a identificar quais
> informações preciso guardar em variáveis e por que elas são necessárias.

**Investigando possíveis erros**

> Apresente pequenos códigos com erros de lógica. Deixe que eu tente identificar
> os erros antes de apresentar a solução.

**Explorando a segurança**

> Crie exemplos simples de sistemas de acesso fictícios e me desafie a
> identificar condições esquecidas que poderiam causar falhas de segurança.

**Desenvolvendo meu raciocínio**

> Apresente um problema e me ajude a organizar meu raciocínio antes de escrever
> código. Faça perguntas, uma de cada vez, sem entregar a solução pronta.

**Criando algo novo**

> Sugira pequenos programas que eu possa desenvolver utilizando variáveis,
> decisões e operadores lógicos. Considere que ainda estou aprendendo
> programação. Ajude-me a construir minha própria solução.

Consulte a [referência da linguagem Hurtip](../../language-reference.md) sempre
que precisar.

## Agrupando condições

Vamos voltar ao mercado.

Imagine que o suco precisa:

- Custar até R$ 10,00.
- Estar dentro da validade.
- Ser da marca A ou da marca B.

Podemos organizar essas condições:

```hurtip
create preco = 8
create dentroDaValidade = true
create marca = "Marca B"

// Verificar as marcas aceitas
create marcaAceita = (marca == "Marca A" or marca == "Marca B")

// Verificar as condições da compra
if (preco <= 10 and dentroDaValidade and marcaAceita) {
    view("Comprar o suco")
} else {
    view("Procurar outra opção")
}
```

Utilizamos parênteses para agrupar as condições relacionadas à marca e
armazenamos o resultado na variável `marcaAceita`.

Separar parte do raciocínio pode facilitar a compreensão do código.

Não precisamos escrever tudo em uma única linha para desenvolver uma boa
solução.

## Vamos revisar o que aprendemos?

Leia cada situação e escolha a resposta que você acredita estar correta.

### 01 — Comprando um suco

O suco precisa estar dentro da validade e custar até R$ 10,00.

Qual operador devemos utilizar?

- [ ] `and` (E)
- [ ] `or` (OU)
- [ ] `not` (NÃO)

### 02 — Escolhendo uma fruta

Você pode comer uma maçã ou uma banana. Não precisa encontrar as duas.

Qual operador devemos utilizar?

- [ ] `and` (E)
- [ ] `or` (OU)
- [ ] `not` (NÃO)

### 03 — Entrando em uma conta

Para entrar, a conta não pode estar bloqueada.

Qual operador representa a palavra NÃO?

- [ ] `and` (E)
- [ ] `or` (OU)
- [ ] `not` (NÃO)

### 04 — Guardando informações

Precisamos guardar o preço de um suco. Qual nome seria mais adequado para essa
variável?

- [ ] `preco`
- [ ] `marca`
- [ ] `quantidade`

### 05 — Identificando problemas

Esquecemos de verificar a validade antes de comprar um suco.

Isso poderia causar um comportamento indesejado no nosso programa?

- [ ] Sim
- [ ] Não

Não precisa acertar tudo de primeira. Errar também faz parte do aprendizado!

### 06 — E se esquecermos alguma situação?

Ao criar um programa, esquecemos de prever uma situação que poderia acontecer.

Isso pode fazer com que o programa apresente um comportamento inesperado?

- [ ] Sim, isso pode gerar um bug.
- [ ] Não, o programa sempre saberá o que fazer.
- [ ] Não, bugs acontecem apenas quando escrevemos uma palavra incorretamente.

## Antes de continuar

Aprendemos que podemos combinar condições para desenvolver decisões mais
específicas.

| Operador | Comportamento                                           |
| -------- | ------------------------------------------------------- |
| `and`    | Todas as condições combinadas precisam ser verdadeiras. |
| `or`     | Pelo menos uma condição precisa ser verdadeira.         |
| `not`    | Inverte o valor de uma condição.                        |

Não se preocupe em memorizar o código. Procure compreender o raciocínio por trás
dele.

Mas imagine que precisamos verificar essas mesmas condições diversas vezes.

Lembra da história do mercado? E se precisássemos visitar cem mercados em vez de
apenas dois?

Precisaríamos escrever novamente todas as instruções?

No próximo capítulo, vamos descobrir como identificar padrões e repetir
instruções.

---

[Anterior: Tomando decisões](04-decisions.md) | [Voltar ao módulo](README.md) |
[Próximo: Identificando padrões e repetições](06-repetition.md)
