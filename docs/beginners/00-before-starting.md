# 00 — Antes de começar, conheça algumas coisas

Você não precisa dominar todos esses assuntos antes de começar a programar.

Mas conhecer algumas ferramentas e conceitos vai ajudar você a entender como
desenvolvemos, organizamos e compartilhamos nossos projetos.

Explore cada assunto no seu ritmo. Volte a este material sempre que precisar.

## O que é open source?

Um projeto open source disponibiliza seu código-fonte sob uma licença que
permite estudar, utilizar, modificar e compartilhar o código conforme suas
condições.

A Hurtip faz parte desse universo.

Você pode explorar nosso código, propor mudanças e participar do seu
desenvolvimento.

## O que são Git e GitHub?

Imagine que você modificou um programa e percebeu que alguma coisa deixou de
funcionar.

Como recuperar uma versão anterior? Como descobrir o que mudou?

O Git permite registrar o histórico de alterações de um projeto e acompanhar sua
evolução.

O GitHub é uma plataforma onde podemos hospedar repositórios, compartilhar
projetos e colaborar com outras pessoas.

| Ferramenta | Responsabilidade                             |
| ---------- | -------------------------------------------- |
| Git        | Controlar o histórico de alterações.         |
| GitHub     | Hospedar projetos e facilitar a colaboração. |

São ferramentas diferentes que podem trabalhar juntas.

[Crie sua conta no GitHub](https://github.com/).

## O que é um repositório?

Um repositório reúne os arquivos de um projeto e, quando utiliza Git, seu
histórico de alterações.

Ele pode conter código, documentação, testes, imagens e outros recursos.

Seus repositórios também podem fazer parte do seu portfólio, mostrando o que
você está aprendendo e construindo.

## Quais arquivos um projeto pode ter?

Um projeto não é feito apenas de código.

| Arquivo              | Para que serve?                                        |
| -------------------- | ------------------------------------------------------ |
| `README.md`          | Apresenta o projeto e explica como utilizá-lo.         |
| `LICENSE`            | Define as condições de utilização do código.           |
| `CONTRIBUTING.md`    | Orienta quem deseja colaborar.                         |
| `CHANGELOG.md`       | Registra mudanças importantes entre versões.           |
| `CODE_OF_CONDUCT.md` | Estabelece princípios de convivência.                  |
| `.gitignore`         | Define arquivos não rastreados que o Git deve ignorar. |
| `SECURITY.md`        | Orienta como comunicar problemas de segurança.         |

Nem todo projeto precisa começar com todos esses arquivos.

Um README e uma licença adequada já são um bom começo para seu primeiro projeto
open source.

## O que é um commit?

Um commit registra um conjunto de alterações no histórico de um projeto.

Sua mensagem ajuda outras pessoas a compreender o que foi modificado.

Alguns exemplos seguindo o padrão Conventional Commits:

| Mensagem                      | Significado                  |
| ----------------------------- | ---------------------------- |
| `feat: add calculator`        | Adiciona uma funcionalidade. |
| `fix: correct calculation`    | Corrige um problema.         |
| `docs: update README`         | Atualiza a documentação.     |
| `test: add calculation tests` | Adiciona testes.             |

Não precisa memorizar esse padrão agora.

O importante é registrar alterações de maneira organizada e compreensível.

## Algumas palavras que você encontrará

| Termo        | Quando utilizar?                             |
| ------------ | -------------------------------------------- |
| Clone        | Criar uma cópia local de um repositório.     |
| Branch       | Trabalhar em alterações separadamente.       |
| Fork         | Criar uma cópia de um repositório no GitHub. |
| Issue        | Registrar um problema, ideia ou proposta.    |
| Commit       | Registrar alterações no histórico.           |
| Push         | Enviar commits para um repositório remoto.   |
| Pull         | Buscar e integrar alterações remotas.        |
| Pull Request | Propor alterações para revisão e integração. |
| Release      | Disponibilizar uma versão do projeto.        |

Vamos conhecer alguns desses recursos na prática.

## Vamos criar nosso primeiro Fork?

Um Fork permite experimentar mudanças sem modificar diretamente o projeto
original.

Você pode utilizá-lo para estudar, desenvolver funcionalidades, corrigir
problemas ou preparar uma contribuição.

1. Entre na sua conta do GitHub.
2. Acesse o [repositório da Hurtip](https://github.com/Hurtip/Hurtip).
3. Localize o botão `Fork`.
4. Clique em `Create fork`.

Agora você possui uma cópia da Hurtip em sua conta.

As alterações realizadas no seu Fork não modificam automaticamente o projeto
original.

Não precisa modificar nenhum código neste momento. Explore os arquivos e conheça
o projeto.

## Quando criar uma Issue?

Uma Issue permite registrar algo que precisa ser discutido, investigado ou
desenvolvido.

Você pode utilizá-la para:

- Comunicar um problema.
- Identificar um erro na documentação.
- Compartilhar uma ideia.
- Propor uma funcionalidade.

Antes de criar uma Issue, verifique se alguém já registrou algo semelhante.

Não precisa saber resolver um problema para ajudar a identificá-lo.

[Conheça as Issues da Hurtip](https://github.com/Hurtip/Hurtip/issues).

## Quando criar um Pull Request?

Um Pull Request permite propor alterações para que outras pessoas possam
analisar, discutir e revisar.

Você pode utilizá-lo para compartilhar uma correção, funcionalidade, melhoria na
documentação ou novos testes.

Uma contribuição não é aceita automaticamente. A revisão ajuda a manter a
qualidade e a segurança do projeto.

[Conheça os Pull Requests da Hurtip](https://github.com/Hurtip/Hurtip/pulls).

### Pull e Pull Request são a mesma coisa?

Não.

| Recurso      | Finalidade                                                      |
| ------------ | --------------------------------------------------------------- |
| Pull         | Buscar e integrar alterações remotas utilizando Git.            |
| Pull Request | Propor alterações para revisão em uma plataforma como o GitHub. |

Apesar dos nomes semelhantes, possuem responsabilidades diferentes.

## Como esses recursos trabalham juntos?

Imagine que você encontrou uma informação incorreta na documentação da Hurtip.

Pode comunicar o problema através de uma Issue. Se quiser participar da solução,
poderá seguir um caminho como este:

```text
Identificar um problema
        |
Criar uma Issue
        |
Criar um Fork
        |
Clonar o repositório
        |
Criar uma Branch
        |
Realizar a alteração
        |
Registrar um Commit
        |
Enviar com Push
        |
Abrir um Pull Request
        |
Revisão da contribuição
```

Caso sua contribuição seja aceita, ela poderá fazer parte do histórico da
Hurtip.

Essa sequência é apenas um exemplo. Nem toda contribuição exige uma Issue ou um
Fork.

Uma pequena correção também é uma contribuição.

Vamos explorar esse processo com mais detalhes em
[Você também pode fazer parte disso](07-contributing.md).

## Explore com a IA

Você pode utilizar a inteligência artificial para compreender esses conceitos
antes de aprender seus comandos.

| Quero entender... | Posso perguntar...                               |
| ----------------- | ------------------------------------------------ |
| Open source       | O que é open source e como posso participar?     |
| Git e GitHub      | Qual é a diferença entre essas ferramentas?      |
| Repositórios      | Como posso organizar meu primeiro projeto?       |
| Documentação      | Quais arquivos meu projeto realmente precisa?    |
| Commits           | Como registrar alterações de maneira organizada? |
| Fork e Branch     | Como experimentar sem afetar o projeto original? |
| Issues            | Como descrever um problema ou uma ideia?         |
| Pull Requests     | Como compartilhar uma contribuição?              |

Experimente também:

> Explique como Git, GitHub, Fork, Branch, Commit, Issue e Pull Request
> trabalham juntos. Utilize um exemplo de duas pessoas desenvolvendo um pequeno
> projeto open source.

Questione as respostas e procure compreender os comandos antes de executá-los.

[Explore outras maneiras de utilizar a IA](using-ai.md).

## Conheça o projeto do qual você faz parte

Explore o [repositório da Hurtip](https://github.com/Hurtip/Hurtip).

Observe os arquivos, os commits, as Issues, os Pull Requests e a documentação.

Tente identificar os conceitos que acabamos de conhecer.

Encontrou algo que não entende? Pergunte.

Percebeu algo que poderia melhorar? Compartilhe.

Você também pode colaborar enquanto aprende.

## Precisamos aprender tudo isso agora?

Não.

Este documento apresenta ferramentas e conceitos que você encontrará durante seu
aprendizado.

Você pode começar a programar, explorar a lógica de programação e conhecer essas
ferramentas conforme precisar delas.

Escolha seu próximo passo:

- [Introdução à programação](01-getting-started.md).
- [Lógica de programação](logic/README.md).

O conhecimento é livre. O caminho é seu. A construção é coletiva.

**A Hurtip é do povo. De pessoas, para pessoas.**

---

**Explore. Questione. Experimente. Construa. Compartilhe.**

**Próxima etapa:** [Por onde começar?](01-getting-started.md).

[Voltar ao guia de aprendizado](README.md).
