# Dividindo problemas em partes menores

Imagine que você precisa arrumar seu quarto.

Existem roupas, brinquedos, livros e sapatos espalhados por todos os lados.

Por onde começar?

Você pode começar guardando as roupas, depois os livros e, por último, os
brinquedos.

Percebeu o que fizemos?

Em vez de tentar resolver tudo de uma vez, dividimos o problema em pequenas
tarefas.

Na programação, podemos fazer a mesma coisa.

Chamamos isso de decomposição (_decomposition_).

## Vamos organizar nosso computador?

Imagine que sua pasta de Downloads está cheia de arquivos misturados.

Existem fotos, músicas, vídeos e documentos.

Queremos criar um programa que organize tudo isso automaticamente.

Podemos dividir nosso problema em pequenas tarefas:

1. Encontrar os arquivos.
2. Descobrir o tipo de cada arquivo.
3. Verificar se existe uma pasta para guardá-lo.
4. Colocar cada arquivo na pasta correta.
5. Informar que a organização terminou.

Agora temos pequenas tarefas para resolver.

Não precisamos fazer tudo de uma vez.

Podemos resolver uma tarefa, verificar se ela funciona e depois partir para a
próxima.

<!-- discovery:logic-decomposition-01 -->

## E se precisarmos fazer a mesma coisa várias vezes?

Lembra da nossa história do mercado?

Imagine que precisamos calcular quanto vamos gastar comprando alguns produtos.

- Dois sucos de R$ 8,00.
- Três chocolates de R$ 6,00.
- Um pacote de arroz de R$ 12,00.

Em todas essas situações, precisamos fazer o mesmo cálculo:

Preço × Quantidade.

Em vez de escrever o mesmo cálculo várias vezes, podemos guardar essas
instruções e utilizá-las sempre que precisarmos.

É para isso que podemos utilizar uma função (_function_).

## Criando nossa primeira função

Na Hurtip, utilizamos a palavra `function` para criar uma função.

```hurtip
function calcularTotal(preco, quantidade) {
    return preco * quantidade
}
```

Imagine essa função como uma pequena máquina.

Colocamos duas informações nela, a máquina faz o cálculo e nos entrega o
resultado.

```text
Preço: 8       Quantidade: 2
     |              |
     +------+-------+
            |
      calcularTotal
            |
            v
            16
```

Vamos entender cada parte?

| Instrução            | O que estamos dizendo ao computador?                   |
| -------------------- | ------------------------------------------------------ |
| `function`           | Vamos criar uma função.                                |
| `calcularTotal`      | Este será o nome da nossa função.                      |
| `preco, quantidade`  | Estas são as informações que a função precisa receber. |
| `return`             | Entregue o resultado.                                  |
| `preco * quantidade` | Multiplique o preço pela quantidade.                   |

As informações que uma função espera receber são chamadas de parâmetros
(_parameters_).

## Como podemos utilizar nossa função?

Agora que criamos nossa função, podemos utilizá-la sempre que precisarmos.

```hurtip
view(calcularTotal(8, 2))
view(calcularTotal(6, 3))
view(calcularTotal(12, 1))
```

O resultado será:

```text
16
18
12
```

Observe que não precisamos escrever o cálculo novamente.

Apenas entregamos informações diferentes para a mesma função.

Chamamos isso de reutilização de código.

## Como outras linguagens criam funções?

Cada linguagem possui sua própria maneira de escrever instruções.

Observe como podemos começar a criar essa mesma função em diferentes linguagens:

| Linguagem  | Início da função                                        |
| ---------- | ------------------------------------------------------- |
| Python     | `def calcularTotal(preco, quantidade):`                 |
| JavaScript | `function calcularTotal(preco, quantidade)`             |
| C++        | `double calcularTotal(double preco, double quantidade)` |
| Hurtip     | `function calcularTotal(preco, quantidade)`             |

Não precisa decorar essas diferenças.

O mais importante é entender que, mesmo utilizando palavras diferentes, a ideia
continua sendo a mesma.

Durante nosso aprendizado, utilizaremos nomes em português para facilitar a
compreensão.

Você também encontrará muitos programas que utilizam nomes em inglês.

## Voltando ao nosso organizador de arquivos

Lembra que uma das nossas tarefas era descobrir o tipo de cada arquivo?

Imagine os seguintes arquivos:

| Arquivo        | Tipo      |
| -------------- | --------- |
| `foto.png`     | Imagem    |
| `trabalho.pdf` | Documento |
| `musica.mp3`   | Música    |

A parte que aparece depois do ponto é chamada de extensão do arquivo.

Podemos utilizar essa informação para ajudar nosso programa a identificar o tipo
de arquivo.

Vamos criar uma função para cuidar dessa tarefa?

```hurtip
function identificarTipo(extensao) {
    if (extensao == "png" or extensao == "jpg") {
        return "Imagens"
    }

    if (extensao == "pdf" or extensao == "txt") {
        return "Documentos"
    }

    return "Outros"
}
```

Nossa função recebe uma extensão, verifica as possibilidades e devolve uma
resposta.

Agora podemos experimentar:

```hurtip
view(identificarTipo("png"))
view(identificarTipo("pdf"))
view(identificarTipo("mp3"))
```

O resultado será:

```text
Imagens
Documentos
Outros
```

Por que `mp3` aparece como "Outros"?

Porque ainda não ensinamos nossa função a identificar arquivos de música.

Perceba que estamos utilizando conhecimentos que aprendemos nos capítulos
anteriores.

Estamos juntando pequenas coisas que aprendemos para criar algo novo.

Por enquanto, nosso programa apenas identifica tipos de arquivos pelas extensões
informadas. Ele ainda não organiza arquivos reais.

## Cada parte cuida de uma tarefa

Imagine uma equipe trabalhando em nosso organizador de arquivos.

Cada pessoa pode cuidar de uma tarefa diferente.

Podemos organizar nosso programa da mesma maneira:

```text
Organizador de arquivos
    |
    +-- Encontrar arquivos
    +-- Identificar tipos
    +-- Verificar pastas
    +-- Mover arquivos
    +-- Mostrar resultados
```

Se nosso programa estiver identificando uma imagem como documento, já sabemos
por onde começar a procurar o erro.

Podemos investigar a parte responsável por identificar os tipos de arquivos.

Não precisamos investigar o programa inteiro de uma vez.

## Precisamos dividir tudo?

Não.

Imagine que você precisa guardar apenas um livro.

Não faz sentido criar dez pequenas tarefas para fazer algo tão simples.

Na programação, também precisamos pensar assim.

Dividimos um problema quando isso nos ajuda a entender, organizar ou reutilizar
nossas instruções.

O objetivo é facilitar, não complicar.

## Vamos testar o que aprendemos?

Escolha a alternativa que você acredita estar correta.

### 01 — Por onde começar?

Queremos criar um programa para organizar centenas de arquivos.

Qual seria uma boa maneira de começar?

- [ ] Dividir o problema em pequenas tarefas.
- [ ] Tentar resolver todas as tarefas ao mesmo tempo.

### 02 — Reutilizando instruções

Precisamos fazer o mesmo cálculo para dez produtos diferentes.

Como podemos evitar escrever o mesmo cálculo várias vezes?

- [ ] Criando uma função que podemos reutilizar.
- [ ] Criando uma cópia do cálculo para cada produto.

### 03 — Recebendo informações

Nossa função calcula o preço total de uma compra.

Quais informações ela precisa receber?

- [ ] O nome e a cor do produto.
- [ ] O preço e a quantidade do produto.

### 04 — Entregando um resultado

Uma função recebe dois números, realiza um cálculo e precisa devolver o
resultado.

Qual instrução podemos utilizar na Hurtip?

- [ ] `create`
- [ ] `return`
- [ ] `if`

### 05 — Investigando um problema

Nosso organizador está colocando imagens na pasta de documentos.

Qual parte devemos investigar primeiro?

- [ ] A parte que identifica os tipos de arquivos.
- [ ] A parte que informa que a organização terminou.

### 06 — Reutilizando uma função

Criamos uma função para calcular o preço total de dois sucos.

Podemos utilizar essa mesma função para calcular o preço total de três
chocolates?

- [ ] Sim, basta fornecer informações diferentes.
- [ ] Não, precisamos criar outra função para cada produto.

### 07 — Organizando nossas ideias

Precisamos dividir absolutamente todas as instruções de um programa em funções?

- [ ] Sim, quanto mais funções, melhor.
- [ ] Não, devemos dividir quando isso ajuda a organizar nossa solução.

## Explore com a inteligência artificial

Você também pode utilizar a inteligência artificial para praticar o que
aprendemos.

**Aprendendo a dividir problemas**

> Apresente uma tarefa simples do cotidiano e me ajude a dividi-la em pequenas
> partes. Faça perguntas e deixe que eu tente encontrar minhas próprias
> respostas.

**Entendendo funções**

> Explique como funcionam as funções na programação utilizando exemplos simples
> do cotidiano. Considere que estou começando a aprender.

**Aprendendo a reutilizar código**

> Apresente situações em que utilizar uma função pode evitar que eu escreva as
> mesmas instruções várias vezes. Deixe que eu tente identificar essas
> situações.

## Antes de continuar

Neste capítulo, aprendemos que podemos:

- Dividir um problema em pequenas tarefas.
- Criar funções para guardar instruções.
- Reutilizar uma função com informações diferentes.
- Investigar erros em partes específicas do programa.

Mas imagine que nosso organizador encontra dois arquivos com o mesmo nome.

O que ele deveria fazer?

Substituir um deles? Alterar o nome? Manter os dois?

Nem sempre conseguimos imaginar todas as situações na primeira tentativa.

No próximo capítulo, vamos aprender a investigar erros e melhorar nossas
soluções.

---

[Anterior: Identificando padrões e repetições](06-repetition.md) |
[Próximo: Investigando erros e possibilidades](08-logical-errors.md)
