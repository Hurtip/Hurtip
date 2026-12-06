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

## Experimente

### Desafio 01 — Escolhendo um produto

Acrescente uma nova regra ao programa do mercado: o suco não pode possuir açúcar
adicionado.

Depois, investigue o comportamento do programa utilizando diferentes preços,
marcas e condições.

### Desafio 02 — Protegendo uma conta

Desenvolva instruções para permitir o acesso a uma conta somente quando:

- O nome de usuário estiver correto.
- A senha estiver correta.
- A conta não estiver bloqueada.

Experimente criar uma tabela-verdade e representar sua solução em pseudocódigo
ou utilizando a Hurtip.

O que aconteceria se você utilizasse `or` no lugar de `and`?

## Explore com a inteligência artificial

Apresente sua solução para uma inteligência artificial:

> Estou aprendendo operadores lógicos. Analise minhas condições, apresente
> combinações que possam revelar falhas e me ajude a investigar os resultados
> sem entregar a solução pronta.

Se quiser continuar praticando:

> Apresente desafios envolvendo os operadores E, OU e NÃO. Apresente um desafio
> por vez, aguarde minha resposta e aumente a dificuldade conforme eu evoluir.
> Utilize a documentação da Hurtip como referência para os exemplos em código.

Experimente também pedir que a inteligência artificial apresente uma mesma
solução em diferentes linguagens de programação.

Consulte a [referência da linguagem Hurtip](../../language-reference.md) sempre
que precisar.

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
