# Extensão para Visual Studio Code

A Hurtip possui uma extensão oficial para o Visual Studio Code,
desenvolvida para facilitar a escrita de código, melhorar a experiência
de desenvolvimento e auxiliar no aprendizado da linguagem.

A extensão utiliza os recursos nativos do Visual Studio Code e funciona
independentemente do interpretador Hurtip.

## Recursos

- Reconhecimento de arquivos `.hurtip`.
- Identificação da linguagem Hurtip.
- Destaque de sintaxe personalizado.
- Destaque de palavras reservadas, variáveis e funções.
- Destaque de strings, números e valores booleanos.
- Suporte à notação científica.
- Destaque de operadores aritméticos, relacionais e lógicos.
- Fechamento automático de delimitadores.
- Indentação automática.
- Suporte a comentários de linha.
- Snippets de código.
- Autocomplete contextual.
- Tema de cores Hurtip Origin.
- Tema de ícones Seti + Hurtip.

## Hurtip Origin

O Hurtip Origin é o tema escuro oficial da linguagem Hurtip.

Seu objetivo é estabelecer uma identidade visual própria e melhorar
a legibilidade do código.

| Elemento | Cor |
| --- | --- |
| Constantes numéricas | `#64FF9A` |
| Sequências de incremento e decremento | `#CCFF33` |

O tema também personaliza as cores da interface, do editor e do
terminal integrado.

### Ativação

1. Abra a paleta de comandos com `Ctrl + Shift + P`.
2. Pesquise por `Preferences: Color Theme`.
3. Selecione `Hurtip Origin`.

O destaque sintático de um operador não implica necessariamente
suporte à sua execução pelo interpretador.

## IntelliSense

A extensão possui um provedor próprio de autocomplete, implementado
em JavaScript utilizando a API nativa do Visual Studio Code.

### Palavras reservadas

O autocomplete oferece sugestões para 17 palavras e elementos
reservados da linguagem.

### Funções internas

- `view()`
- `read()`
- `write()`

### Bibliotecas nativas

O autocomplete contextual oferece sugestões para as bibliotecas
nativas registradas no catálogo da extensão.

| Biblioteca | Funções catalogadas |
| --- | ---: |
| `math` | 37 |
| `string` | 10 |
| Total | 47 |

As funções matemáticas incluem as funções sem argumentos que
retornam as constantes `PI`, `E` e `PHI`.

Para explorar as funções disponíveis, importe uma biblioteca e
digite seu nome seguido de um ponto.

```hurtip
import "math"

create result = math.sqrt(16)
view(result)
```

O autocomplete também possui suporte ao reconhecimento de aliases.

```hurtip
import "math" as m

view(m.sum(10, 20))
```

As sugestões apresentam assinaturas, descrições e campos editáveis
para os argumentos das funções.

Pressione `Ctrl + Space` para solicitar sugestões manualmente.

## Snippets

A extensão disponibiliza 14 snippets oficiais.

| Prefixo | Finalidade |
| --- | --- |
| `create` | Declaração de variável |
| `function` | Declaração de função |
| `if` | Estrutura condicional |
| `ifelse` | Estrutura condicional completa |
| `else` | Bloco alternativo |
| `while` | Estrutura de repetição |
| `for` | Estrutura de repetição com contador |
| `view` | Exibição de valores |
| `read` | Entrada de dados |
| `write` | Saída de dados |
| `import` | Importação de biblioteca |
| `importas` | Importação de biblioteca com alias |
| `load` | Carregamento de módulo |
| `loadas` | Carregamento de módulo com alias |

Os snippets possuem campos editáveis que permitem navegar entre
os argumentos e demais elementos utilizando a tecla `Tab`.

## Identidade visual

O projeto possui uma identidade visual própria, incluindo ícones
personalizados para arquivos `.hurtip`.

O ícone da Hurtip foi integrado ao tema Seti do Visual Studio Code,
preservando os ícones existentes para os demais tipos de arquivos.

O tema de ícones é identificado como **Seti + Hurtip**.

Para ativá-lo:

1. Abra a paleta de comandos.
2. Pesquise por `Preferences: File Icon Theme`.
3. Selecione `Seti + Hurtip`.

## Arquitetura

A extensão utiliza uma arquitetura modular, separando a configuração
da linguagem, os recursos visuais, os metadados e a lógica de
assistência ao programador.

```text
vscode-extension/
├── package.json
├── language-configuration.json
├── .vscodeignore
├── README.md
├── README.pt-BR.md
├── CHANGELOG.md
├── CHANGELOG.pt-BR.md
├── icons/
├── snippets/
│   └── hurtip.json
├── syntaxes/
│   └── hurtip.tmLanguage.json
├── themes/
│   └── hurtip-origin-color-theme.json
└── src/
    ├── extension.js
    ├── data/
    │   ├── language.js
    │   └── libraries.js
    └── providers/
        └── completionProvider.js
```

### Responsabilidades

| Arquivo | Responsabilidade |
| --- | --- |
| `package.json` | Metadados e registro dos recursos |
| `language-configuration.json` | Configuração da edição de código |
| `hurtip.tmLanguage.json` | Gramática TextMate |
| `hurtip-origin-color-theme.json` | Configuração do tema de cores |
| `snippets/hurtip.json` | Estruturas reutilizáveis de código |
| `extension.js` | Ativação e registro dos provedores |
| `language.js` | Metadados da linguagem |
| `libraries.js` | Catálogo das bibliotecas nativas |
| `completionProvider.js` | Lógica de autocomplete |

A extensão não necessita de dependências externas de execução
para fornecer os recursos atuais de IntelliSense.

## Desenvolvimento e testes

Para testar a extensão localmente, abra o diretório
`vscode-extension` no Visual Studio Code.

Utilize `F5` para iniciar o ambiente de desenvolvimento da extensão,
quando configurado.

Também é possível gerar um pacote de desenvolvimento:

```bash
cd vscode-extension

npx @vscode/vsce package --out /tmp/hurtip-dev.vsix

code --install-extension /tmp/hurtip-dev.vsix --force
```

Após a instalação, recarregue a janela do Visual Studio Code.

## Limitações atuais

- O catálogo de bibliotecas é estático.
- O reconhecimento de importações utiliza expressões regulares.
- Não existe análise semântica completa do código.
- O autocomplete ainda não analisa todos os escopos da linguagem.
- A extensão não inclui o interpretador Hurtip.
- A extensão não executa programas por conta própria.

## Estado atual

A extensão permanece em desenvolvimento experimental e possui
versionamento independente do interpretador.

A versão atual registrada no manifesto é `0.3.0`.

As novas funcionalidades de IntelliSense e o tema Hurtip Origin
fazem parte das melhorias em preparação para o próximo lançamento.

## Distribuição e documentação

- [Visual Studio Code Marketplace](https://marketplace.visualstudio.com/items?itemName=hurtip.hurtip-language)
- [Documentação em português](../vscode-extension/README.pt-BR.md)
- [Documentação em inglês](../vscode-extension/README.md)
- [Histórico de alterações em português](../vscode-extension/CHANGELOG.pt-BR.md)
- [Histórico de alterações em inglês](../vscode-extension/CHANGELOG.md)
- [Download do interpretador](https://github.com/Hurtip/Hurtip/releases)
