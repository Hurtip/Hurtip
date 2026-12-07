# Do raciocínio ao código

Lembra daquele dia em que sua mãe pediu para você comprar um suco de laranja?

Começamos com uma instrução aparentemente simples.

Conforme investigamos o problema, descobrimos que precisávamos considerar
preços, marcas, disponibilidade, validade e outras possibilidades.

Agora temos conhecimentos que nos permitem organizar uma solução para esse
problema.

Mas como podemos explicar essa solução para um computador?

## Relembrando nosso problema

Precisamos encontrar um suco de laranja que:

- Custe até R$ 10,00.
- Esteja dentro da validade.
- Seja da marca A ou da marca B.
- Esteja disponível no mercado.

Caso não encontremos um produto adequado, devemos continuar procurando em outros
mercados.

Nossa busca termina quando encontramos o produto ou quando não existem mais
mercados para visitar.

## Percebeu o quanto aprendemos?

Podemos dividir nosso problema em pequenas responsabilidades:

```text
Sistema de compras
    |
    +-- Receber informações do produto
    +-- Verificar as condições
    +-- Procurar nos mercados
    +-- Encerrar a busca
    +-- Apresentar o resultado
```

Estamos utilizando conhecimentos que desenvolvemos ao longo dos capítulos
anteriores.

| Conhecimento       | Como podemos utilizar?                |
| ------------------ | ------------------------------------- |
| Algoritmos         | Organizar as instruções da compra.    |
| Entrada            | Receber informações sobre o produto.  |
| Processamento      | Verificar as informações recebidas.   |
| Saída              | Apresentar o resultado da busca.      |
| Condições          | Decidir se podemos comprar.           |
| Operadores lógicos | Combinar as regras da compra.         |
| Repetições         | Procurar em diferentes mercados.      |
| Decomposição       | Dividir o problema em partes menores. |

Aquilo que inicialmente parecia uma simples compra agora pode ser representado
por uma sequência organizada de instruções.

## Como podemos explicar isso para um computador?

Até aqui, utilizamos palavras, exemplos e sequências de instruções.

Uma linguagem de programação permite representar essas instruções de uma maneira
que o computador possa executar.

Imagine que encontramos um suco que custa R$ 8,00.

Podemos organizar nossa decisão:

```text
Preço do suco: R$ 8,00

Se o preço for menor ou igual a R$ 10,00:
    Informar que está dentro do orçamento.
Caso contrário:
    Informar que está acima do orçamento.
```

Na Hurtip, podemos representar esse raciocínio:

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

Observe a relação entre aquilo que pensamos e as instruções que escrevemos.

O raciocínio continua sendo o mesmo.

<!-- discovery:logic-to-code-01 -->

## E se utilizarmos outra linguagem?

Podemos representar essa mesma decisão de diferentes maneiras.

### Hurtip

```hurtip
create preco = 8

if (preco <= 10) {
    view("Dentro do orçamento")
} else {
    view("Acima do orçamento")
}
```

### Python

```python
preco = 8

if preco <= 10:
    print("Dentro do orçamento")
else:
    print("Acima do orçamento")
```

### JavaScript

```javascript
let preco = 8;

if (preco <= 10) {
    console.log("Dentro do orçamento");
} else {
    console.log("Acima do orçamento");
}
```

Consegue identificar alguma semelhança?

Nas três linguagens:

- Guardamos uma informação.
- Verificamos uma condição.
- Tomamos uma decisão.
- Apresentamos um resultado.

A maneira de escrever muda, mas a lógica utilizada é a mesma.

É por isso que aprender lógica de programação é importante, independentemente da
linguagem que você escolher utilizar.

## E se alguma informação mudar?

Observe novamente nosso código em Hurtip:

```hurtip
create preco = 12

if (preco <= 10) {
    view("Dentro do orçamento")
} else {
    view("Acima do orçamento")
}
```

Alteramos apenas o preço do suco.

Qual mensagem você acredita que será apresentada?

- [ ] Dentro do orçamento.
- [ ] Acima do orçamento.
- [ ] Nenhuma mensagem.

Tente responder antes de continuar.

O resultado esperado é:

```text
Acima do orçamento
```

Mantivemos as mesmas instruções, mas alteramos uma informação.

Como a condição deixou de ser verdadeira, o programa tomou uma decisão
diferente.

## Podemos combinar outras condições?

O preço não é a única informação importante para nossa compra.

Também precisamos considerar a marca, a validade e a disponibilidade.

Podemos organizar nossa decisão:

```text
Se o preço estiver dentro do orçamento
E a marca for A OU B
E o produto estiver dentro da validade
E estiver disponível:
    Comprar o produto.
Caso contrário:
    Continuar procurando.
```

Lembra dos operadores lógicos?

Estamos combinando diferentes condições para tomar uma decisão.

Mais adiante, vamos descobrir como representar essas condições em código e
reunir diferentes instruções em um programa.

Não precisamos construir tudo de uma vez.

## Vamos testar nosso raciocínio?

Imagine que encontramos diferentes produtos.

| Preço    | Marca | Validade | Disponível |
| -------- | ----- | -------- | ---------- |
| R$ 7,00  | A     | Válido   | Sim        |
| R$ 10,00 | B     | Válido   | Sim        |
| R$ 15,00 | A     | Válido   | Sim        |
| R$ 8,00  | C     | Válido   | Sim        |
| R$ 5,00  | B     | Vencido  | Sim        |
| R$ 9,00  | A     | Válido   | Não        |

Quais produtos atendem a todas as condições da nossa compra?

Agora imagine outras possibilidades:

- E se o mercado estiver fechado?
- E se encontrarmos dois produtos adequados?
- E se nenhum mercado possuir o produto?
- E se quisermos comprar o produto mais barato?

Será que nossas instruções já consideram todas essas situações?

Podemos continuar investigando e melhorando nossa solução.

## E se você criasse suas próprias instruções?

Escolha uma situação do seu cotidiano.

Pode ser:

- Organizar seus arquivos.
- Controlar seus gastos.
- Calcular a pontuação de um jogo.
- Organizar uma lista de tarefas.
- Controlar a iluminação de um ambiente.

Antes de pensar em código, procure responder:

1. Qual problema quero resolver?
2. Quais informações preciso conhecer?
3. Quais decisões precisam ser tomadas?
4. Existe alguma instrução que precisa se repetir?
5. Qual resultado espero encontrar?

Acabamos de organizar os primeiros passos para desenvolver um programa.

Guarde sua ideia.

Você poderá desenvolvê-la nos próximos capítulos.

## Podemos explorar essas ideias com a IA?

Experimente enviar a seguinte instrução:

> Estou aprendendo lógica de programação e ainda não comecei a desenvolver meus
> próprios programas.
>
> Quero utilizar meus conhecimentos para resolver um pequeno problema do
> cotidiano.
>
> Ajude-me a organizar minhas próprias instruções, identificar informações,
> condições e repetições.
>
> Depois que eu apresentar minha solução, mostre como esse raciocínio poderia
> ser representado em código utilizando a Hurtip.
>
> Utilize a documentação oficial como referência:
>
> https://github.com/Hurtip/Hurtip
>
> Não desenvolva tudo imediatamente. Quero compreender a relação entre minhas
> ideias e o código apresentado.
>
> Caso identifique alguma limitação na linguagem, explique o que ainda precisa
> ser investigado ou desenvolvido.

A IA pode apresentar instruções incorretas ou utilizar recursos que ainda não
existem.

Questione suas respostas e procure compreender as soluções apresentadas.

Você ainda não precisa instalar ferramentas ou executar os códigos deste
capítulo.

Nosso objetivo é compreender como nossas ideias podem ser representadas em
código.

## O que conseguimos aprender?

No início, estávamos tentando compreender como resolver um pequeno problema.

Agora conseguimos:

- Compreender problemas.
- Organizar instruções.
- Identificar entradas, processamento e saídas.
- Tomar decisões.
- Combinar condições.
- Identificar padrões e repetições.
- Dividir problemas em partes menores.
- Investigar erros.
- Desenvolver nossas próprias soluções.

Esses conhecimentos não pertencem exclusivamente à Hurtip.

Você poderá utilizá-los ao aprender outras linguagens e desenvolver diferentes
tipos de projetos.

## Vamos criar alguma coisa?

Até aqui, aprendemos a organizar nossas ideias.

Agora vamos descobrir como colocá-las em prática.

Nos próximos capítulos, vamos:

- Preparar nosso ambiente de desenvolvimento.
- Escrever e executar nossos primeiros programas.
- Aprender e criar com a ajuda da IA.
- Investigar problemas em nossos códigos.
- Desenvolver bibliotecas.
- Compartilhar nossos projetos.
- Colaborar com projetos open source.

Não precisa memorizar tudo o que estudamos.

Você poderá retornar aos capítulos anteriores sempre que precisar.

Continue questionando, experimentando e seguindo sua curiosidade.

[Vamos começar a criar](../00-before-starting.md){ .md-button
.md-button--primary }

---

[Anterior: Desafios de raciocínio lógico](09-challenges.md) |
[Próximo: Tudo começa com curiosidade](../00-before-starting.md)
