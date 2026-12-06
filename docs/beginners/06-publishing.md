# Mostre ao mundo o que você criou

Lembra daquele primeiro programa?

Talvez você tenha criado uma biblioteca, resolvido algum desafio ou desenvolvido
algo que nem estava nos nossos exemplos.

Que tal compartilhar?

Não precisa ser algo incrível. Seu projeto pode ajudar alguém, despertar novas
ideias ou simplesmente registrar uma parte da sua história.

## Onde vamos colocar isso?

Conheça duas ferramentas que você provavelmente vai utilizar bastante daqui em
diante: Git e GitHub.

Imagine que você modificou seu programa e, de repente, nada mais funciona.

Como descobrir o que mudou? Como recuperar uma versão anterior?

É aí que entra o **Git**. Ele registra o histórico das alterações do seu
projeto.

O **GitHub** é um espaço onde podemos publicar projetos, compartilhar código e
colaborar com outras pessoas.

São ferramentas diferentes que trabalham muito bem juntas.

Ainda não tem uma conta? [Crie a sua no GitHub](https://github.com/).

## Escolha algo que você criou

Pode ser aquela biblioteca que desenvolvemos, um programa próprio ou alguma
solução encontrada durante os [desafios de lógica](logic/09-challenges.md).

Vamos utilizar nossa biblioteca como exemplo.

Crie uma cópia independente dela:

```bash
cp -r my-library ~/my-library

cd ~/my-library
```

Esses comandos são para ambientes Linux e devem ser executados no diretório que
contém `my-library`.

Se o destino já existir, escolha outro nome. Você também pode copiar a pasta
utilizando o gerenciador de arquivos.

Nossa estrutura pode ficar assim:

```text
my-library/
├── README.md
├── numbers.hurtip
├── main.hurtip
└── tests.hurtip
```

Essa pasta vai se tornar nosso repositório.

Um repositório reúne os arquivos do projeto e, quando utilizamos Git, também
guarda seu histórico de alterações.

## Nem tudo é código

Imagine alguém encontrando seu projeto pela primeira vez.

Como essa pessoa vai descobrir o que ele faz?

É para isso que existe o `README.md`.

Você pode escrever algo simples:

```markdown
# My Library

Uma biblioteca experimental desenvolvida em Hurtip.

Criei este projeto enquanto aprendia programação.

## O que ela faz?

Reúne funções que posso reutilizar em outros programas.
```

Acrescente instruções de utilização, exemplos e informações sobre os testes
conforme seu projeto evoluir.

Existem outros arquivos que você poderá encontrar por aí:

| Arquivo              | O que tem ali?                                  |
| -------------------- | ----------------------------------------------- |
| `README.md`          | Uma apresentação do projeto.                    |
| `LICENSE`            | As condições de utilização do código.           |
| `CONTRIBUTING.md`    | Como outras pessoas podem colaborar.            |
| `CHANGELOG.md`       | O que mudou entre versões.                      |
| `CODE_OF_CONDUCT.md` | Como convivemos no projeto.                     |
| `.gitignore`         | Arquivos não rastreados que o Git deve ignorar. |
| `SECURITY.md`        | Como comunicar problemas de segurança.          |

Não precisa criar tudo isso agora.

Comece com o que faz sentido para seu projeto. Se quiser disponibilizá-lo como
open source, escolha também uma licença adequada.

## Vamos guardar nossa história?

Primeiro, verifique se o Git está instalado:

```bash
git --version
```

Se não estiver, encontre as instruções para seu sistema em
[git-scm.com](https://git-scm.com/downloads).

Abra o terminal dentro da pasta do projeto:

```bash
git init

git status
```

O primeiro comando cria um repositório Git.

O segundo mostra a situação dos nossos arquivos.

Antes de registrar as alterações, precisamos identificar quem está construindo o
projeto:

```bash
git config user.name "Seu nome"

git config user.email "Seu e-mail"
```

Você pode utilizar o endereço privado disponibilizado pelo GitHub caso não
queira expor seu e-mail pessoal nos commits.

## Cada mudança conta uma história

Vamos registrar aquilo que criamos.

```bash
git add README.md numbers.hurtip main.hurtip tests.hurtip
```

Adapte os nomes aos arquivos que realmente existem no seu projeto.

Confira o que será registrado:

```bash
git diff --staged
```

Agora podemos criar nosso primeiro commit:

```bash
git commit -m "feat: create initial Hurtip library"
```

Um commit registra um conjunto de alterações no histórico do projeto.

Você pode consultar esse histórico:

```bash
git log --oneline
```

Com o tempo, seus commits vão mostrar como suas ideias evoluíram.

## O que escrever em um commit?

Por aqui, utilizamos mensagens em inglês e seguimos uma convenção chamada
Conventional Commits.

Alguns exemplos:

```text
feat: add calculator
fix: correct calculation
docs: update README
test: add calculation tests
```

- `feat:` alguma funcionalidade nova.
- `fix:` uma correção.
- `docs:` uma mudança na documentação.
- `test:` uma mudança relacionada aos testes.

Não precisa decorar.

Escreva algo que ajude você e outras pessoas a entender o que mudou.

## Hora de publicar

Entre no [GitHub](https://github.com/) e crie um novo repositório.

1. Escolha um nome para seu projeto.
2. Escreva uma descrição, se quiser.
3. Escolha se ele será público ou privado.
4. Crie o repositório sem adicionar arquivos automaticamente.

Já temos nossos arquivos no computador. Não precisamos criar outro README pelo
GitHub.

Agora vamos conectar nosso projeto ao repositório remoto:

```bash
git branch -M main

git remote add origin https://github.com/SEU-USUARIO/my-library.git

git push -u origin main
```

Substitua `SEU-USUARIO` e `my-library` pelas informações do seu repositório.

O GitHub poderá solicitar autenticação. Você pode utilizar GitHub CLI, SSH ou um
token de acesso.

Nunca coloque senhas ou tokens dentro dos arquivos do projeto.

Depois que o envio terminar, abra seu repositório no navegador.

Seu projeto está lá.

Se escolheu um repositório público, outras pessoas já podem explorá-lo.

## Teve outra ideia?

Não precisa criar outro repositório.

Imagine que você adicionou uma função à sua biblioteca.

Vamos conferir o que mudou:

```bash
git status

git diff
```

Registrar a alteração:

```bash
git add numbers.hurtip

git diff --staged

git commit -m "feat: add new numeric function"
```

E compartilhar:

```bash
git push
```

Seu projeto continua evoluindo.

## Algumas palavras que você vai encontrar

Consulte quando precisar.

| Palavra | O que significa?                                        |
| ------- | ------------------------------------------------------- |
| Clone   | Trazer uma cópia de um repositório para seu computador. |
| Commit  | Registrar alterações no histórico.                      |
| Push    | Enviar commits para um repositório remoto.              |
| Pull    | Buscar e integrar alterações remotas.                   |
| Release | Disponibilizar uma versão do projeto.                   |

Você não precisa utilizar todos esses recursos imediatamente.

Eles vão fazer mais sentido conforme seus projetos crescerem.

## Investigue com a IA

Encontrou um comando que não entende?

Pergunte:

> Estou publicando meu primeiro projeto. Explique o que cada comando Git faz
> antes de eu executá-lo.

Ou:

> Revise meu README e me ajude a explicar o projeto para alguém que nunca
> utilizou Hurtip.

Entenda os comandos antes de executá-los e confira os arquivos que pretende
publicar.

[Explore outras maneiras de utilizar a IA](using-ai.md).

## Seu código também conta uma história

Não precisa esconder seus primeiros projetos porque eles são simples.

Eles mostram de onde você começou, os problemas que encontrou e as coisas que
descobriu pelo caminho.

Seus repositórios também podem fazer parte do seu portfólio.

Continue criando. Continue experimentando.

E, se quiser construir alguma coisa com outras pessoas, temos um próximo passo.

[Construa com a gente →](07-contributing.md)

---

**Explore. Questione. Experimente. Construa. Compartilhe.**

[Voltar ao guia](README.md)
