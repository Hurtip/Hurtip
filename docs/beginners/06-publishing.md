# 06 — Compartilhando o que você criou

Criou um jogo, uma biblioteca ou alguma ferramenta?

Que tal compartilhar com outras pessoas?

Seu projeto não precisa estar completo. Ele pode receber sugestões,
contribuições e crescer enquanto você aprende.

## E se precisarmos voltar atrás?

Lembra de quando falamos sobre preservar o código que já funciona?

Imagine que nossa biblioteca está funcionando, mas uma nova alteração acaba
causando um problema.

Como podemos recuperar a versão anterior?

Poderíamos criar várias cópias:

```text
my-library/
my-library-backup/
my-library-final/
my-library-final-2/
my-library-agora-vai/
```

Mas existe uma maneira mais organizada de acompanhar essas mudanças.

Vamos conhecer o Git.

## Git e GitHub são a mesma coisa?

Não!

Embora trabalhem muito bem juntos, possuem responsabilidades diferentes.

| Ferramenta | O que permite fazer?                              |
| ---------- | ------------------------------------------------- |
| Git        | Registrar e acompanhar alterações no projeto.     |
| GitHub     | Hospedar projetos e colaborar com outras pessoas. |

Podemos utilizar o Git sem o GitHub.

Mas, utilizando os dois, conseguimos acompanhar a evolução do nosso projeto e
compartilhá-lo com outras pessoas.

## Preparando nosso computador

Precisamos instalar o Git.

[Baixar o Git](https://git-scm.com/downloads){ .md-button .md-button--primary }

Escolha seu sistema operacional e siga as instruções de instalação.

Depois, abra um novo terminal no VS Code e execute:

```bash
git --version
```

Se aparecer uma versão do Git, podemos continuar.

Também vamos precisar de uma conta no GitHub.

[Criar uma conta no GitHub](https://github.com/signup){ .md-button
.md-button--primary }

Encontrou alguma dificuldade?

Como já vimos, podemos utilizar a IA para receber orientações durante a
instalação.

## Vamos preparar nosso projeto?

Podemos utilizar a biblioteca que desenvolvemos no capítulo anterior.

Crie uma cópia da pasta `my-library` fora da pasta da Hurtip.

Você pode fazer isso utilizando o gerenciador de arquivos do seu computador.

Depois, abra essa nova pasta no VS Code.

Nossa estrutura ficará assim:

```text
my-library/
├── README.md
├── numbers.hurtip
├── main.hurtip
└── tests.hurtip
```

Também pode utilizar seu jogo ou algum outro projeto que tenha desenvolvido.

Não precisamos incluir o executável da Hurtip dentro do nosso projeto.

Podemos indicar no README onde baixar a linguagem e como executar nossos
códigos.

## Criando nosso primeiro repositório

Abra o terminal do VS Code.

Certifique-se de que está dentro da pasta do seu projeto.

Execute:

```bash
git init
```

Acabamos de criar um repositório Git.

Um repositório permite acompanhar o histórico de alterações de um projeto.

Agora execute:

```bash
git status
```

Esse comando mostra a situação dos nossos arquivos.

Vamos utilizá-lo bastante daqui em diante.

## Quem está criando esse projeto?

O Git precisa saber quem está registrando as alterações.

```bash
git config user.name "Seu nome"
git config user.email "Seu e-mail"
```

Substitua as informações pelas suas.

Essas configurações serão utilizadas neste repositório.

Você também pode utilizar o endereço de e-mail privado disponibilizado pelo
GitHub.

[Conheça as configurações de e-mail](https://github.com/settings/emails).

## Registrando nossa primeira versão

Vamos selecionar os arquivos que queremos registrar:

```bash
git add README.md numbers.hurtip main.hurtip tests.hurtip
```

Agora podemos revisar o conteúdo selecionado:

```bash
git diff --staged
```

Tudo certo?

Vamos registrar nossa primeira versão:

```bash
git commit -m "Initial version of my library"
```

Acabamos de criar nosso primeiro commit.

Imagine um commit como um registro das alterações que realizamos no projeto.

Podemos consultar nosso histórico:

```bash
git log --oneline
```

Conforme criamos novos commits, conseguimos acompanhar a evolução do projeto.

## O que acabamos de fazer?

| Comando             | O que faz?                                  |
| ------------------- | ------------------------------------------- |
| `git init`          | Cria um repositório Git.                    |
| `git status`        | Mostra a situação dos arquivos.             |
| `git add`           | Seleciona alterações para o próximo commit. |
| `git diff --staged` | Mostra as alterações selecionadas.          |
| `git commit`        | Registra as alterações no histórico.        |
| `git log`           | Apresenta o histórico de commits.           |

Não precisa memorizar esses comandos.

Vamos utilizá-los conforme nossos projetos crescem.

## Vamos compartilhar nosso projeto?

Acesse o [GitHub](https://github.com).

1. Entre na sua conta.
2. Crie um novo repositório.
3. Escolha um nome para seu projeto.
4. Adicione uma pequena descrição.
5. Escolha se deseja um repositório público ou privado.

Como já criamos nossos arquivos, não precisamos adicionar outro README, uma
licença ou um `.gitignore` nessa etapa.

Finalize a criação do repositório.

## Conectando nosso projeto ao GitHub

Até agora, nosso repositório existe apenas no computador.

Vamos conectá-lo ao GitHub.

```bash
git branch -M main
```

Esse comando define `main` como o nome da nossa branch atual.

Agora execute:

```bash
git remote add origin https://github.com/SEU-USUARIO/my-library.git
```

Substitua `SEU-USUARIO` pelo seu usuário do GitHub e `my-library` pelo nome do
seu repositório.

Você também pode copiar o endereço disponibilizado pelo próprio GitHub.

Por fim:

```bash
git push -u origin main
```

Esse comando envia nossos commits ao GitHub.

Durante esse processo, poderá ser necessário autenticar sua conta.

Caso encontre dificuldades, consulte a documentação oficial:

[Autenticação no GitHub](https://docs.github.com/pt/authentication).

Nunca compartilhe senhas, tokens de acesso ou chaves privadas com outras pessoas
ou com a IA.

Quando o envio terminar, atualize a página do seu repositório.

Seu projeto está no GitHub!

## E quando modificarmos nosso projeto?

Imagine que acrescentamos uma nova função à nossa biblioteca.

Não precisamos criar outro repositório.

Vamos observar o que mudou:

```bash
git status
git diff
```

Depois, selecionar as alterações:

```bash
git add numbers.hurtip
```

Revisar:

```bash
git diff --staged
```

Registrar:

```bash
git commit -m "feat: add new numeric function"
```

E enviar ao GitHub:

```bash
git push
```

Agora nosso projeto possui um novo registro no histórico.

Podemos repetir esse processo sempre que desenvolvermos alguma coisa nova.

## Vamos criar o hábito de registrar mudanças?

Imagine que queremos adicionar três funcionalidades ao nosso jogo.

Podemos desenvolver, testar e registrar uma funcionalidade de cada vez.

```text
Criar uma funcionalidade
          |
        Testar
          |
   Revisar as mudanças
          |
      Criar commit
          |
   Continuar desenvolvendo
```

Esse hábito também é útil quando estamos desenvolvendo com a ajuda da IA.

Antes de realizar uma nova alteração, podemos registrar aquilo que já funciona.

Assim, temos um histórico para consultar e recuperar versões anteriores.

## E se quisermos voltar atrás?

Imagine que uma alteração feita com a IA acabou causando um problema.

Podemos começar investigando:

```bash
git status
git diff
git log --oneline
```

Esses comandos ajudam a descobrir o que mudou e quais versões registramos.

Antes de executar comandos que descartam alterações, procure entender o que será
removido.

Experimente perguntar à IA:

> Meu projeto estava funcionando antes de uma alteração. Ajude-me a investigar o
> histórico do Git e identificar o que mudou.
>
> Não descarte arquivos ou alterações sem explicar o que será perdido.
>
> Quero preservar meu trabalho e compreender como recuperar uma versão anterior.

Não precisamos aprender todos os comandos do Git de uma vez.

Vamos conhecer outros recursos conforme surgirem novas necessidades.

## Outras pessoas podem utilizar meu código?

Um repositório público permite que outras pessoas visualizem seu projeto.

Mas tornar o código público não significa automaticamente que outras pessoas
possuem permissão para modificá-lo ou redistribuí-lo.

Para isso, podemos utilizar uma licença.

A Hurtip, por exemplo, utiliza a licença MIT.

Essa licença permite utilizar, modificar e distribuir o código, respeitando suas
condições.

Você pode conhecer outras possibilidades:

[Conheça as licenças open source](https://choosealicense.com/).

Escolha uma licença que faça sentido para aquilo que deseja compartilhar.

## Como apresentar nosso projeto?

Lembra do README que criamos anteriormente?

Agora ele será uma das primeiras coisas que outras pessoas encontrarão no
GitHub.

Podemos acrescentar:

- Uma descrição do projeto.
- Exemplos de utilização.
- Instruções para executar o código.
- Imagens ou demonstrações.
- Funcionalidades que queremos desenvolver.
- Informações sobre como colaborar.

Não precisa apresentar um projeto perfeito.

Mostre aquilo que conseguiu construir e o que ainda gostaria de experimentar.

## Podemos aprender Git com a IA?

Claro!

Experimente enviar a seguinte instrução:

> Estou começando a utilizar Git e GitHub. Desenvolvi um pequeno projeto
> utilizando a Hurtip e quero aprender a acompanhar suas alterações e
> compartilhar meu código.
>
> Oriente-me uma etapa de cada vez. Explique o propósito de cada comando antes
> de pedir que eu o execute.
>
> Não sugira comandos que descartem alterações sem explicar os riscos.
>
> Quero compreender o processo, não apenas copiar comandos.

Você também pode consultar:

- [Documentação do Git](https://git-scm.com/doc).
- [Documentação do GitHub](https://docs.github.com/pt).

## Agora é com você

Escolha um projeto que gostaria de compartilhar.

- [ ] Criar um repositório Git.
- [ ] Registrar a primeira versão.
- [ ] Criar um repositório no GitHub.
- [ ] Publicar o código.
- [ ] Melhorar o README.
- [ ] Desenvolver e registrar uma nova funcionalidade.

Pode ser uma biblioteca, um jogo, uma calculadora ou qualquer outra ideia.

O tamanho do projeto não importa.

## Que tal construir com outras pessoas?

Agora que sabemos compartilhar nossos projetos, podemos conhecer o trabalho de
outros desenvolvedores, explorar códigos e descobrir maneiras de colaborar.

Na próxima etapa, vamos descobrir como participar de projetos open source,
incluindo a própria Hurtip.

---

[Anterior: Criando código reutilizável](05-first-library.md) |
[Próximo: Construa com a gente](07-contributing.md)
