# Hurtip

[English](https://github.com/Hurtip/Hurtip/blob/main/vscode-extension/README.md)
| **Português (Brasil)**

![Hurtip](icons/hurtip-file.png)

Extensão oficial do Visual Studio Code para a Hurtip, uma linguagem de
programação independente, experimental e de código aberto.

![Version](https://img.shields.io/badge/version-0.3.0-38BDF8)
![License](https://img.shields.io/badge/license-MIT-38BDF8)
![Status](https://img.shields.io/badge/status-experimental-38BDF8)
![Open Source](https://img.shields.io/badge/open-source-38BDF8)

## Sobre a Hurtip

A Hurtip é uma linguagem de programação independente desenvolvida em C++17.

O projeto explora simplicidade, experimentação e acessibilidade, incentivando
pessoas a aprender programação, desenvolver seus próprios projetos e contribuir
com o desenvolvimento de código aberto.

## Recursos da extensão

- Destaque de sintaxe para arquivos `.hurtip`.
- Destaque de declarações de variáveis e funções.
- Estruturas condicionais e de repetição.
- Operadores aritméticos, relacionais e lógicos.
- Arrays e importação de módulos.
- Valores booleanos e notação científica.
- Destaque para `view()`, `read()` e `write()`.
- Fechamento automático de colchetes, chaves, parênteses e aspas.
- Suporte a comentários de linha.
- Ícones oficiais dos arquivos Hurtip.
- Tema de ícones Seti + Hurtip.

## Hurtip Origin

O Hurtip Origin é o tema escuro oficial da Hurtip, desenvolvido para
proporcionar uma identidade visual própria e melhorar a legibilidade
do código.

- Destaque de sintaxe personalizado.
- Constantes numéricas em verde (`#64FF9A`).
- Destaque das sequências `++` e `--` em verde-lima (`#CCFF33`).
- Cores personalizadas para o editor e o terminal.

Para ativar o Hurtip Origin:

1. Abra a paleta de comandos com `Ctrl + Shift + P`.
2. Pesquise por `Preferences: Color Theme`.
3. Selecione `Hurtip Origin`.

## IntelliSense

A extensão oferece autocomplete, documentação contextual e assistência
de parâmetros para desenvolvedores Hurtip.

- Autocomplete de 17 palavras reservadas.
- Autocomplete das funções internas `view()`, `read()` e `write()`.
- Sugestões de bibliotecas nativas durante a importação.
- Autocomplete contextual de 47 funções das bibliotecas nativas.
- Reconhecimento de aliases de bibliotecas.
- Assinaturas e descrições de funções nas sugestões.
- Campos editáveis para os argumentos das funções.
- Indentação automática.

### Autocomplete de bibliotecas nativas

Importe uma biblioteca nativa e digite seu nome seguido de um ponto
para explorar as funções disponíveis.

```hurtip
import "math"

create resultado = math.sqrt(16)
view(resultado)
```

O autocomplete também reconhece aliases:

```hurtip
import "math" as m

view(m.sum(10, 20))
```

Pressione `Ctrl + Space` para abrir manualmente as sugestões.

O catálogo atual inclui 37 funções matemáticas e 10 funções da
biblioteca de manipulação de textos.

### Documentação contextual (Hover Documentation)

Passe o mouse sobre palavras reservadas, funções internas ou funções
das bibliotecas nativas para consultar sua documentação.

- Documentação de 17 palavras reservadas.
- Documentação de 3 funções internas.
- Documentação de 47 funções das bibliotecas nativas.
- Exibição de assinaturas e descrições.
- Reconhecimento de aliases.

```hurtip
import "math" as m

create result = m.pow(2, 8)
view(result)
```

Passe o mouse sobre `pow` para visualizar sua documentação.

### Assistência de parâmetros (Signature Help)

Apresenta as assinaturas das funções e destaca o parâmetro ativo
durante a escrita dos argumentos.

- Ativação automática ao digitar parênteses e vírgulas.
- Destaque do parâmetro ativo.
- Reconhecimento de chamadas aninhadas.
- Suporte a aliases de bibliotecas.
- Tratamento de vírgulas dentro de strings e arrays.

Pressione `Ctrl + Shift + Espaço` para solicitar manualmente
a assistência de parâmetros.

### Autocomplete de símbolos personalizados

A extensão reconhece declarações de variáveis e funções anteriores
à posição do cursor.

```hurtip
create frequency = 440
create amplitude = 0.15

function calculateWave(frequency, amplitude)
{
    return frequency * amplitude
}

view(calculateWave(frequency, amplitude))
```

Ao digitar `fre`, a extensão sugere `frequency`.

Ao digitar `cal`, a extensão sugere `calculateWave` com campos
editáveis para seus argumentos.

Utilize a tecla `Tab` para navegar entre os argumentos.

### Limitações atuais do IntelliSense

- Reconhecimento de símbolos baseado em análise textual.
- Ausência de análise semântica completa dos escopos.
- Parâmetros locais ainda não são sugeridos individualmente.
- Declarações posteriores ao cursor não são sugeridas.
- Possibilidade de sugestões duplicadas em situações de shadowing.
- Hover e Signature Help de funções personalizadas ainda não disponíveis.
- Assinaturas simplificadas das funções internas.

## Snippets de código

A Hurtip oferece 14 snippets oficiais para simplificar tarefas comuns
de programação.

| Prefixo | Descrição |
| --- | --- |
| `create` | Declaração de variável |
| `function` | Declaração de função |
| `if` | Estrutura condicional |
| `ifelse` | Estrutura if-else |
| `else` | Bloco condicional alternativo |
| `while` | Estrutura de repetição while |
| `for` | Estrutura de repetição for |
| `view` | Exibição de valores |
| `read` | Entrada de dados pelo console |
| `write` | Saída de dados pelo console |
| `import` | Importação de biblioteca nativa |
| `importas` | Importação de biblioteca com alias |
| `load` | Carregamento de módulo |
| `loadas` | Carregamento de módulo com alias |

Digite o prefixo do snippet, pressione `Ctrl + Space` e selecione
a sugestão desejada.

Utilize a tecla `Tab` para navegar entre os campos editáveis.

## Histórico de alterações

- [Português brasileiro](https://github.com/Hurtip/Hurtip/blob/main/vscode-extension/CHANGELOG.pt-BR.md)
- [English](https://github.com/Hurtip/Hurtip/blob/main/vscode-extension/CHANGELOG.md)

## Seu primeiro programa

```hurtip
create nome = read("Qual é o seu nome? ")

view("Olá, " + nome)
view("Bem-vindo à Hurtip!")
```

## Por onde começar?

1. Instale a extensão da Hurtip.
2. Baixe o interpretador da linguagem.
3. Crie um arquivo com a extensão `.hurtip`.
4. Comece a escrever seu primeiro programa.

O interpretador está disponível para Windows e Linux (x64).

[Baixar Hurtip](https://github.com/Hurtip/Hurtip/releases)

A extensão oferece suporte à edição de código. Ela não inclui o interpretador
nem executa programas Hurtip por conta própria.

## Tema de ícones

Para ativar o Seti + Hurtip:

1. Abra a paleta de comandos com `Ctrl + Shift + P`.
2. Pesquise por `Preferences: File Icon Theme`.
3. Selecione `Seti + Hurtip`.

## Aprenda com a Hurtip

Nunca escreveu uma linha de código?

O Hurtip Learning é uma plataforma educacional gratuita criada para ajudar
iniciantes a explorar a programação por meio de exercícios práticos, lógica de
programação e colaboração em projetos de código aberto.

Aprenda no seu próprio ritmo, experimente com código e utilize a inteligência
artificial como ferramenta de aprendizado.

O material está disponível em português brasileiro.

[Explore o Hurtip Learning](https://hurtip.github.io/learning/)

## Mais que uma linguagem de programação

A Hurtip é uma iniciativa independente que explora tecnologia, educação e
desenvolvimento de código aberto.

Nosso objetivo é construir um movimento underground onde pessoas curiosas,
autodidatas, iniciantes e desenvolvedores experientes possam experimentar,
compartilhar conhecimento e construir algo juntos.

Você não precisa ter experiência em programação para fazer parte dessa
comunidade.

## Estado do projeto

A Hurtip permanece em desenvolvimento experimental.

Esta extensão foi desenvolvida considerando a sintaxe disponível na Hurtip
v0.1.0-alpha.3.

Os recursos, a sintaxe e o comportamento da linguagem podem evoluir conforme o
desenvolvimento avança.

## Contribua com o projeto

Contribuições, experimentos, sugestões e críticas construtivas são bem-vindos.

Você pode contribuir:

- Desenvolvendo programas e bibliotecas.
- Reportando erros e comportamentos inesperados.
- Melhorando a documentação.
- Sugerindo novos recursos para a linguagem.
- Contribuindo com o interpretador ou a extensão.
- Compartilhando conhecimento com a comunidade.

## Links úteis

- [Repositório oficial](https://github.com/Hurtip/Hurtip)
- [Downloads](https://github.com/Hurtip/Hurtip/releases)
- [Hurtip Learning](https://hurtip.github.io/learning/)
- [Discussões da comunidade](https://github.com/Hurtip/Hurtip/discussions)
- [Reportar um problema](https://github.com/Hurtip/Hurtip/issues)
- [Apoiar o projeto](https://github.com/sponsors/joao01020)

## Créditos de terceiros

O tema de ícones Seti + Hurtip é baseado nos projetos:

- [Seti UI](https://github.com/jesseweed/seti-ui), desenvolvido por Jesse Weed.
- [Visual Studio Code](https://github.com/microsoft/vscode), desenvolvido pela
  Microsoft.

As licenças originais e os avisos de direitos autorais estão incluídos no pacote
da extensão.

## Licença

A extensão da Hurtip é distribuída sob a licença MIT.

Os componentes de terceiros estão sujeitos às suas respectivas licenças.

---

**Independente. Experimental. Código aberto.**

**Aprenda. Experimente. Crie. Contribua.**
