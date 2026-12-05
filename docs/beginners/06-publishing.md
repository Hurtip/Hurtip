# 06 — Compartilhando o que você criou

Você teve uma ideia, escreveu código, encontrou problemas, experimentou soluções
e construiu alguma coisa.

E agora?

Talvez outra pessoa tenha interesse em conhecer o que você criou.

Talvez alguém queira utilizar seu programa, sugerir uma melhoria ou desenvolver
alguma coisa a partir dele.

Vamos descobrir como compartilhar nosso trabalho.

## Não precisa estar perfeito

É comum pensar que precisamos terminar completamente um projeto antes de
apresentá-lo para outras pessoas.

Mas quando um projeto está realmente terminado?

Sempre podemos encontrar alguma coisa para melhorar, uma ideia para experimentar
ou um problema para investigar.

A própria Hurtip está em desenvolvimento.

Você pode compartilhar um projeto experimental, explicar suas limitações e
continuar trabalhando nele.

O que você construiu até agora já faz parte do seu aprendizado.

## Você conhece o GitHub?

O GitHub é uma plataforma onde podemos armazenar código, acompanhar mudanças,
compartilhar projetos e colaborar com outras pessoas.

É onde estamos construindo a Hurtip.

Você pode explorar projetos de outras pessoas, descobrir como foram
desenvolvidos e publicar os seus.

Se ainda não possui uma conta, pode criar uma gratuitamente:

[GitHub](https://github.com)

Não precisa ter experiência para começar.

## Vamos conhecer o Git?

Imagine que você está desenvolvendo um programa.

Hoje adicionou uma função.

Amanhã modificou outra.

Depois percebeu que uma mudança causou um problema e gostaria de entender o que
aconteceu.

O Git permite acompanhar o histórico dessas mudanças.

Podemos registrar diferentes momentos do desenvolvimento, comparar alterações e
investigar como nosso projeto evoluiu.

O Git e o GitHub não são a mesma coisa.

| Ferramenta | Para que serve?                                   |
| ---------- | ------------------------------------------------- |
| Git        | Acompanhar e registrar mudanças no código.        |
| GitHub     | Hospedar projetos e colaborar com outras pessoas. |

Se você acompanhou a primeira etapa deste guia, provavelmente já possui o Git
instalado.

Para verificar:

```bash
git --version
```

## Vamos preparar nosso projeto?

Na etapa anterior, desenvolvemos uma pequena biblioteca.

Podemos utilizar esse projeto como exemplo.

Antes de publicá-lo, vamos criar uma cópia em um diretório independente da
Hurtip.

A partir do diretório da Hurtip, execute:

```bash
cp -r my-library ~/my-library
cd ~/my-library
```

Escolha outro destino caso já exista uma pasta com esse nome.

Nossa estrutura será parecida com esta:

```text
my-library/
├── README.md
├── numbers.hurtip
├── main.hurtip
└── tests.hurtip
```

Agora temos um projeto independente.

Não precisamos publicar o código inteiro da Hurtip junto com nossa biblioteca.

Podemos explicar na documentação que ela precisa da Hurtip para funcionar.

## Como alguém vai entender o que criamos?

Imagine encontrar um projeto interessante, mas não saber o que ele faz ou como
executá-lo.

É aqui que entra o `README.md`.

Esse arquivo normalmente apresenta o projeto para quem está conhecendo o
repositório.

Você pode começar respondendo algumas perguntas:

- O que desenvolvi?
- Qual problema esse projeto resolve?
- Como outra pessoa pode utilizá-lo?
- Quais funcionalidades estão disponíveis?
- O que ainda precisa ser desenvolvido?

Não precisa escrever uma documentação enorme.

Experimente criar algo parecido com isto:

```markdown
# My Library

Uma biblioteca experimental escrita em Hurtip.

## Funcionalidades

- Calcular o dobro de um número.
- Calcular o triplo de um número.
- Calcular o quadrado de um número.

## Utilização

A biblioteca pode ser carregada em outros programas Hurtip.

## Status

Projeto experimental em desenvolvimento.

Ideias, sugestões e contribuições são bem-vindas.
```

Adapte essas informações ao que você realmente desenvolveu.

Você também pode contar um pouco sobre o que aprendeu durante a construção do
projeto.

## Vamos registrar nossa primeira versão?

Dentro do diretório do seu projeto, execute:

```bash
git init
```

Esse comando inicia um repositório Git.

Agora experimente:

```bash
git status
```

O Git vai apresentar informações sobre o estado atual do projeto.

Antes de registrar mudanças, precisamos identificar quem está realizando essas
alterações.

Caso ainda não tenha configurado o Git:

```bash
git config user.name "Seu nome"
git config user.email "Seu e-mail"
```

Você também pode utilizar o endereço privado fornecido pelo GitHub para não
expor seu e-mail pessoal.

Agora vamos selecionar os arquivos do projeto:

```bash
git add README.md numbers.hurtip main.hurtip tests.hurtip
```

Confira o que será registrado:

```bash
git status
```

Depois:

```bash
git commit -m "Initial version of my Hurtip library"
```

Acabamos de criar um commit.

Um commit registra um conjunto de mudanças no histórico do projeto.

Você pode visualizar esse histórico:

```bash
git log --oneline
```

Conforme seu projeto evolui, novos commits poderão contar essa história.

## Vamos publicar no GitHub?

Entre na sua conta do GitHub e crie um novo repositório.

Escolha um nome que represente seu projeto.

Para este exemplo, podemos utilizar `my-library`.

Como já temos arquivos e um commit no computador, crie o repositório sem
adicionar README, licença ou gitignore automaticamente.

Depois, volte ao terminal:

```bash
git branch -M main
```

Vamos conectar nosso projeto ao repositório remoto:

```bash
git remote add origin https://github.com/SEU-USUARIO/my-library.git
```

Substitua `SEU-USUARIO` pelo seu nome de usuário no GitHub.

Caso tenha escolhido outro nome para o repositório, ajuste também o endereço.

Agora podemos enviar nosso código:

```bash
git push -u origin main
```

O GitHub poderá solicitar autenticação.

Siga as orientações apresentadas pela plataforma.

Depois, abra seu repositório no navegador.

Se tudo funcionou, seu projeto estará disponível no GitHub.

## O que acabamos de fazer?

Vamos entender os comandos que utilizamos.

| Comando          | O que faz?                                |
| ---------------- | ----------------------------------------- |
| `git init`       | Inicia um repositório Git.                |
| `git status`     | Mostra o estado atual do projeto.         |
| `git add`        | Seleciona mudanças para o próximo commit. |
| `git commit`     | Registra as mudanças selecionadas.        |
| `git log`        | Exibe o histórico de commits.             |
| `git remote add` | Associa um repositório remoto.            |
| `git push`       | Envia commits para o repositório remoto.  |

Não precisa decorar todos esses comandos agora.

Você poderá consultá-los conforme precisar.

Com o tempo, eles vão fazer parte do seu desenvolvimento.

## E quando modificarmos nosso projeto?

Imagine que você adicionou uma nova função à biblioteca.

Depois de testar a funcionalidade, podemos registrar essa mudança.

```bash
git status
git diff
```

Observe quais arquivos foram modificados.

Depois:

```bash
git add numbers.hurtip
git commit -m "Add new numeric function"
git push
```

Caso tenha modificado testes ou documentação, revise e adicione esses arquivos
também.

Agora seu projeto possui um novo momento registrado em seu histórico.

Experimente consultar os commits pelo GitHub.

Você poderá acompanhar a evolução do que está construindo.

## Compartilhar também envolve responsabilidade

Antes de publicar um projeto, observe quais informações estão presentes nos
arquivos.

Evite compartilhar:

- Senhas.
- Tokens de acesso.
- Chaves de API.
- Informações pessoais.
- Arquivos privados.
- Código de terceiros sem respeitar sua licença.

Também é interessante entender como as licenças de software funcionam.

Publicar código em um repositório público não significa automaticamente permitir
que qualquer pessoa o utilize, modifique ou redistribua.

Uma licença estabelece essas condições.

A Hurtip utiliza a licença MIT.

Você pode explorar diferentes licenças aqui:

[Choose a License](https://choosealicense.com/)

Escolha uma licença compatível com aquilo que deseja permitir e com as
dependências utilizadas no projeto.

## Seu projeto também faz parte do seu portfólio

Um portfólio não precisa começar com projetos complexos.

Uma pequena biblioteca, uma ferramenta experimental ou um jogo podem demonstrar
diferentes conhecimentos.

Você pode mostrar:

- O problema que decidiu resolver.
- Como organizou o código.
- Quais decisões tomou.
- Como investigou os erros.
- Quais testes realizou.
- O que aprendeu durante o desenvolvimento.

O histórico do projeto também permite acompanhar sua evolução.

Não precisa esconder que está aprendendo.

O processo de aprendizado faz parte daquilo que você está construindo.

## Onde a IA pode ajudar?

Podemos utilizar a IA para compreender comandos, organizar a documentação e
revisar nosso projeto antes de publicá-lo.

Experimente perguntar:

> Estou preparando meu primeiro projeto para publicar no GitHub. Explique quais
> arquivos precisam fazer parte do repositório e me ajude a identificar
> informações que não deveriam ser publicadas.

Ou:

> Ajude-me a escrever uma documentação para esta biblioteca. Utilize apenas as
> funcionalidades que realmente existem no código e destaque suas limitações.

Se encontrar algum problema com o Git:

> Explique o que esta mensagem de erro significa. Quero entender o estado atual
> do meu repositório antes de executar novos comandos.

Não execute comandos que você não compreende, principalmente aqueles que removem
arquivos ou alteram o histórico do projeto.

Questione, investigue e decida.

## Que tal compartilhar com a comunidade?

Você desenvolveu alguma coisa utilizando a Hurtip?

Compartilhe.

Conte o que tentou construir, quais dificuldades encontrou e o que descobriu.

Talvez alguém tenha interesse em utilizar seu projeto.

Talvez outra pessoa esteja tentando resolver um problema parecido.

Ou talvez sua ideia inspire uma nova funcionalidade na própria Hurtip.

Você não precisa ter milhares de usuários para que seu projeto seja
interessante.

## Um desafio para você

Escolha algum projeto que desenvolveu durante este guia.

Pode ser o jogo de perguntas, uma biblioteca ou qualquer outra ideia que tenha
experimentado.

Tente:

- Organizar os arquivos.
- Executar e testar o projeto.
- Escrever uma pequena documentação.
- Registrar as mudanças com Git.
- Publicar o repositório no GitHub.
- Compartilhar o que aprendeu.

O projeto não precisa estar perfeito.

Ele precisa representar algo que você compreende e consegue continuar
desenvolvendo.

## Isso pode ser apenas o começo

Até aqui, você explorou programação, desenvolveu projetos, investigou problemas
e descobriu como compartilhar seu trabalho.

Mas não precisamos parar por aqui.

Na próxima etapa, vamos descobrir como o conhecimento que você adquiriu pode
fazer parte de outros projetos, inclusive da própria Hurtip.

---

**Etapa anterior:** [Criando código em algo reutilizável](05-first-library.md)

**Próxima etapa:** [Você também pode fazer parte disso](07-contributing.md)

[Voltar ao guia para iniciantes](README.md)
