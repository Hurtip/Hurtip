# Do raciocínio ao código

Lembra daquele dia em que sua mãe pediu para você comprar um suco de laranja?

Começamos com uma instrução aparentemente simples. Conforme investigamos o
problema, descobrimos que precisávamos considerar preços, marcas,
disponibilidade, validade e outras possibilidades.

Ao longo dos capítulos anteriores, aprendemos diferentes maneiras de organizar
nossas ideias e desenvolver soluções.

Agora vamos descobrir como representar esse raciocínio através do código.

## Relembrando nosso problema

Precisamos encontrar um suco de laranja que atenda às seguintes condições:

- Custar até R$ 10,00.
- Estar dentro da validade.
- Ser da marca A ou da marca B.
- Estar disponível no mercado.

Caso não encontremos um produto adequado, devemos continuar procurando em outros
mercados.

Nossa busca termina quando encontramos um produto que atende às condições ou
quando não existem mais mercados para visitar.

## Organizando nossas ideias

Antes de escrever código, podemos dividir nosso problema em pequenas
responsabilidades:

```text
Sistema de compras
    |
    +-- Receber informações do produto
    +-- Verificar as condições
    +-- Procurar nos mercados
    +-- Encerrar a busca
    +-- Apresentar o resultado
```

Perceba que estamos utilizando conhecimentos que desenvolvemos ao longo dos
capítulos anteriores.

| Conceito     | Aplicação                             |
| ------------ | ------------------------------------- |
| Algoritmos   | Organizar as instruções da compra.    |
| Informações  | Conhecer os dados do produto.         |
| Condições    | Decidir se podemos comprar.           |
| Operadores   | Combinar as regras da compra.         |
| Repetições   | Procurar em diferentes mercados.      |
| Decomposição | Dividir o problema em partes menores. |

Cada conceito nos ajuda a resolver uma parte do problema.

## Como podemos representar isso em código?

Até agora, utilizamos palavras, exemplos e sequências de instruções para
representar nossas ideias.

Uma linguagem de programação permite escrever essas instruções de uma maneira
que o computador possa executar.

Imagine que encontramos um suco que custa R$ 8,00.

Podemos organizar nossa decisão:

```text
Preço do suco: R$ 8,00

Se o preço for menor ou igual a R$ 10,00:
    Informar que o preço está dentro do orçamento.
Caso contrário:
    Informar que o preço está acima do orçamento.
```

Na Hurtip, podemos representar esse mesmo raciocínio:

```hurtip
create preco = 8

if (preco <= 10) {
    view("Dentro do orçamento")
} else {
    view("Acima do orçamento")
}
```

Resultado esperado:

```text
Dentro do orçamento
```

Você ainda não precisa compreender cada palavra ou símbolo desse código.

Observe apenas a relação entre as instruções que organizamos anteriormente e o
código que acabamos de apresentar.

O raciocínio continua sendo o mesmo.

## E se alguma informação mudar?

Imagine que o preço do suco passe de R$ 8,00 para R$ 12,00.

```hurtip
create preco = 12

if (preco <= 10) {
    view("Dentro do orçamento")
} else {
    view("Acima do orçamento")
}
```

Qual mensagem você acredita que será apresentada?

Tente responder antes de continuar.

O resultado esperado é:

```text
Acima do orçamento
```

Alteramos uma informação, mas mantivemos as mesmas instruções.

Nosso programa passou a apresentar um resultado diferente porque a condição
deixou de ser verdadeira.

Essa é uma pequena demonstração de como podemos utilizar a lógica de programação
para desenvolver nossos próprios programas.

## Podemos utilizar outras condições?

O preço não é a única informação importante para realizar nossa compra.

Também precisamos considerar a marca, a validade e a disponibilidade do produto.

Podemos representar esse raciocínio:

```text
Se o preço estiver dentro do orçamento
E a marca for aceita
E o produto estiver dentro da validade
E estiver disponível:
    Comprar o produto.
Caso contrário:
    Continuar procurando.
```

Lembra dos operadores lógicos?

Estamos utilizando o operador E para combinar diferentes condições.

Mais adiante, vamos descobrir como representar essas condições em código e como
reunir diferentes instruções em um único programa.

Não precisamos construir tudo de uma vez.

## Vamos experimentar?

Você ainda não precisa instalar nenhuma ferramenta ou executar os códigos
apresentados neste capítulo.

Utilize o que aprendeu até aqui para investigar algumas situações:

| Situação                  | O que deveria acontecer? |
| ------------------------- | ------------------------ |
| O suco custa R$ 7,00.     |                          |
| O suco custa R$ 10,00.    |                          |
| O suco custa R$ 15,00.    |                          |
| O suco está vencido.      |                          |
| O suco está indisponível. |                          |

Imagine que as demais condições estejam corretas em cada situação.

Experimente preencher mentalmente a tabela ou anotar suas respostas.

Depois, pense em outras possibilidades que ainda não consideramos.

E se o mercado estiver fechado?

E se existirem dois produtos adequados com preços diferentes?

E se nenhum mercado possuir o produto solicitado?

Organize suas ideias antes de pensar em como escrever o código.

## Explore com a inteligência artificial

Você pode utilizar uma inteligência artificial para investigar como seu
raciocínio pode ser representado através do código.

Experimente enviar a seguinte instrução:

> Estou aprendendo lógica de programação e ainda não comecei a escrever meus
> próprios códigos. Apresente uma situação simples do cotidiano e ajude-me a
> organizar uma sequência de instruções para resolvê-la. Depois que eu
> apresentar minha solução, mostre como esse raciocínio poderia ser representado
> em código, utilizando a documentação oficial da linguagem Hurtip. Explique
> apenas o necessário para que eu consiga relacionar o código com minhas
> próprias instruções.

Você pode fornecer o endereço do repositório oficial da Hurtip para ajudar a IA
a conhecer a linguagem:

https://github.com/Hurtip/Hurtip

A inteligência artificial pode apresentar instruções incorretas ou utilizar
recursos que ainda não existem na linguagem.

Questione as respostas e procure compreender a relação entre o problema, o
raciocínio e o código apresentado.

O objetivo agora não é desenvolver um programa completo, mas compreender como
nossas ideias podem ser representadas através da programação.

## O que aprendemos até aqui?

Ao longo desta etapa, aprendemos a:

- Compreender problemas.
- Organizar sequências de instruções.
- Identificar entradas, processamento e saídas.
- Tomar decisões.
- Combinar condições.
- Identificar padrões e repetições.
- Dividir problemas em partes menores.
- Investigar erros e possibilidades.
- Desenvolver e questionar nossas próprias soluções.

Esses conhecimentos não pertencem exclusivamente à Hurtip.

Você poderá utilizá-los ao aprender Python, JavaScript, C++, Java ou outras
linguagens de programação.

A maneira de escrever o código pode mudar, mas sua capacidade de compreender
problemas e desenvolver soluções continuará sendo útil.

## Vamos colocar nossas ideias em prática?

Até aqui, desenvolvemos nossa lógica de programação sem precisar instalar
ferramentas ou escrever programas completos.

Agora vamos começar uma nova etapa.

Vamos preparar nosso computador, conhecer a Hurtip e utilizar o que aprendemos
para desenvolver nossos primeiros programas.

Não precisa memorizar tudo o que estudamos.

Você poderá retornar aos capítulos anteriores sempre que precisar.

O importante é continuar experimentando, questionando e aprendendo enquanto
cria.

---

**Explore. Questione. Experimente. Construa. Compartilhe.**

**A Hurtip é do povo. De pessoas, para pessoas.**

[Anterior: Desafios de raciocínio lógico](09-challenges.md) |
[Próximo: Tudo começa com curiosidade](../00-before-starting.md)
