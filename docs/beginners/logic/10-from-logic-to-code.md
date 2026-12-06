# Do raciocínio ao código

Lembra daquele dia em que sua mãe pediu para você comprar um suco de laranja?

Começamos com uma instrução aparentemente simples. Conforme investigamos o
problema, descobrimos que precisávamos considerar preços, marcas,
disponibilidade, validade e outras possibilidades.

Agora temos conhecimentos suficientes para representar parte desse raciocínio em
um programa.

Vamos reunir o que aprendemos até aqui.

## Compreendendo nosso problema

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

Antes de escrever código, podemos dividir o problema em pequenas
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

Perceba que já estamos utilizando a decomposição de problemas.

Também conseguimos identificar outros conceitos:

| Conceito           | Aplicação                            |
| ------------------ | ------------------------------------ |
| Variáveis          | Armazenar informações dos produtos.  |
| Condições          | Decidir se podemos comprar.          |
| Operadores lógicos | Combinar as regras da compra.        |
| Repetições         | Procurar em diferentes mercados.     |
| Funções            | Organizar e reutilizar verificações. |

## Representando nossas informações

Vamos simular um produto encontrado no mercado.

```hurtip
create preco = 8
create marca = "Marca B"
create dentroDaValidade = true
create disponivel = true
```

Essas variáveis representam as informações necessárias para tomar nossa decisão.

Em um programa real, essas informações poderiam vir de um arquivo, de um banco
de dados ou de outro sistema.

Por enquanto, vamos utilizar valores definidos diretamente no código.

## Criando uma função

Podemos criar uma função responsável por verificar se um produto atende às
nossas condições.

```hurtip
// Verificar se o produto atende às regras da compra
function produtoAceito(preco, marca, dentroDaValidade, disponivel) {
    create marcaAceita = (marca == "Marca A" or marca == "Marca B")

    return preco <= 10 and marcaAceita and dentroDaValidade and disponivel
}
```

Essa função recebe as informações do produto e devolve `true` ou `false`.

Podemos testar seu comportamento:

```hurtip
view(produtoAceito(8, "Marca B", true, true))
view(produtoAceito(12, "Marca A", true, true))
```

Resultado esperado:

```text
true
false
```

Antes de desenvolver o restante do programa, já podemos verificar se uma parte
da nossa solução funciona.

## Procurando em diferentes mercados

Agora precisamos representar os produtos encontrados em diferentes mercados.

Podemos utilizar arrays, estruturas que permitem armazenar vários valores em uma
mesma variável.

```hurtip
create precos = [12, 8, 9]
create marcas = ["Marca A", "Marca C", "Marca B"]
```

Cada posição representa um mercado.

Na Hurtip, assim como em diversas outras linguagens, a primeira posição de um
array possui o índice `0`.

| Mercado | Índice | Preço    | Marca   |
| ------- | ------ | -------- | ------- |
| 1       | 0      | R$ 12,00 | Marca A |
| 2       | 1      | R$ 8,00  | Marca C |
| 3       | 2      | R$ 9,00  | Marca B |

Podemos acessar uma informação utilizando seu índice:

```hurtip
view(precos[0])
view(marcas[2])
```

Resultado esperado:

```text
12
Marca B
```

Não precisamos memorizar esse novo recurso agora. Basta compreender que podemos
organizar várias informações e acessá-las quando necessário.

## Reunindo nossas instruções

Agora podemos desenvolver uma primeira versão completa do nosso programa.

Crie um arquivo chamado `mercado.hurtip`:

```hurtip
// Verificar as condições da compra
function produtoAceito(preco, marca, dentroDaValidade, disponivel) {
    create marcaAceita = (marca == "Marca A" or marca == "Marca B")

    return preco <= 10 and marcaAceita and dentroDaValidade and disponivel
}

// Informações dos produtos encontrados nos mercados
create precos = [12, 8, 9]
create marcas = ["Marca A", "Marca C", "Marca B"]
create validades = [true, true, true]
create disponibilidades = [true, true, true]

create encontrado = false

// Procurar um produto adequado
for (create i = 0; i < precos.length; ++i) {
    view("Visitando mercado", i + 1)

    if (produtoAceito(precos[i], marcas[i], validades[i], disponibilidades[i])) {
        view("Produto encontrado:", marcas[i])
        view("Preco: R$", precos[i])

        encontrado = true
        break
    }
}

// Informar quando nenhum produto for encontrado
if (not encontrado) {
    view("Nenhum produto atende as condicoes")
}
```

A propriedade `length` informa a quantidade de elementos do array.

Utilizamos `break` para encerrar a busca assim que encontramos um produto
adequado.

Execute o programa:

```bash
./build/hurtip mercado.hurtip
```

Resultado esperado:

```text
Visitando mercado 1
Visitando mercado 2
Visitando mercado 3
Produto encontrado: Marca B
Preco: R$ 9
```

Perceba que reunimos diferentes conceitos para resolver um único problema.

Não precisamos compreender todas as instruções imediatamente. Retorne aos
capítulos anteriores sempre que necessário.

## Será que nosso programa funciona em outras situações?

Vamos investigar algumas possibilidades:

| Situação                             | Comportamento esperado                     |
| ------------------------------------ | ------------------------------------------ |
| Produto adequado no primeiro mercado | Encerrar a busca imediatamente.            |
| Produto acima do orçamento           | Continuar procurando.                      |
| Produto vencido                      | Continuar procurando.                      |
| Produto indisponível                 | Continuar procurando.                      |
| Nenhum produto adequado              | Informar que a busca terminou sem sucesso. |

Experimente modificar os valores dos arrays e comparar os resultados.

Ao adicionar novos mercados, mantenha todos os arrays com a mesma quantidade de
elementos e na mesma ordem.

Essa é uma limitação da maneira como organizamos nossas informações nesta
primeira versão.

## Podemos melhorar nossa solução?

Lembra das instruções originais da nossa história?

Ainda existem possibilidades que não implementamos:

- Procurar outra marca quando a preferida estiver indisponível.
- Comprar laranjas caso nenhum suco seja encontrado.
- Comparar preços entre diferentes mercados.
- Considerar o custo do deslocamento.
- Permitir que o usuário defina seu próprio orçamento.

Não precisamos implementar tudo de uma vez.

Escolha uma possibilidade, organize suas ideias e experimente acrescentá-la ao
programa.

## Explore com a inteligência artificial

Apresente seu programa para uma inteligência artificial:

> Estou aprendendo lógica de programação utilizando a Hurtip. Analise meu
> programa, identifique suas limitações e me ajude a desenvolver uma nova
> funcionalidade por vez. Utilize a documentação oficial da linguagem e preserve
> os comportamentos que já funcionam.

Você também pode investigar outras soluções:

> Apresente diferentes maneiras de resolver esse problema. Explique as vantagens
> e desvantagens de cada abordagem e me ajude a compreender como podemos reduzir
> verificações desnecessárias sem comprometer o resultado.

Consulte a [referência da linguagem Hurtip](../../language-reference.md) sempre
que precisar.

## O que aprendemos até aqui?

Ao longo deste módulo, exploramos como:

- Compreender problemas.
- Desenvolver algoritmos.
- Organizar informações.
- Tomar decisões.
- Combinar condições.
- Reutilizar instruções.
- Dividir problemas complexos.
- Investigar erros.
- Desenvolver e testar soluções.

Utilizamos a Hurtip para colocar esses conhecimentos em prática, mas eles não
pertencem exclusivamente a uma linguagem de programação.

Você poderá encontrar esses mesmos conceitos em Python, JavaScript, C++, Java e
diversas outras linguagens.

A sintaxe pode mudar. Sua capacidade de compreender problemas e desenvolver
soluções continuará sendo útil.

## E agora?

Este módulo não representa o fim do seu aprendizado.

Experimente criar seus próprios programas, investigar novas possibilidades e
compartilhar suas descobertas com a comunidade.

Você também pode continuar explorando:

- [Introdução à programação](../README.md).
- [Criando código reutilizável](../05-first-library.md).
- [Compartilhando o que você criou](../06-publishing.md).
- [Contribuindo com a Hurtip](../07-contributing.md).
- [Explorando com inteligência artificial](../using-ai.md).

Talvez você ainda tenha dúvidas. Talvez algumas instruções ainda pareçam
complicadas.

Continue experimentando.

Você não precisa conhecer todas as respostas para começar a construir algo.

**Explore. Questione. Experimente. Construa. Compartilhe.**

**A Hurtip é do povo. De pessoas, para pessoas.**

---

[Anterior: Desafios de raciocínio lógico](09-challenges.md) |
[Voltar ao módulo](README.md)
