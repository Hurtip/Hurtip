# Histórico de Alterações

Todas as alterações relevantes da extensão Hurtip para o Visual Studio
Code são documentadas neste arquivo.

[English version](CHANGELOG.md)

## [Não lançado]

### Adicionado

- Hurtip Origin, tema escuro oficial da Hurtip.
- Destaque personalizado de números (`#64FF9A`).
- Destaque personalizado de `++` e `--` (`#CCFF33`).
- 14 snippets oficiais de código.
- Campos editáveis com navegação pela tecla Tab.
- Campos vinculados para variáveis de controle dos loops.
- Autocomplete de 17 palavras reservadas.
- Autocomplete de 3 funções internas.
- Autocomplete contextual das bibliotecas `math` e `string`.
- Sugestões para 47 funções das bibliotecas nativas.
- Reconhecimento de aliases de bibliotecas.
- Assinaturas e descrições de funções nas sugestões.
- Campos editáveis para argumentos das funções.
- Regras de indentação automática.

### Alterado

- Introdução de uma arquitetura modular em JavaScript.
- Centralização dos metadados da linguagem e das bibliotecas.
- Melhorias no destaque contextual de sintaxe.

### Corrigido

- Configuração dos comentários de linha.
- Registro e carregamento dos snippets.
- Comportamento do provedor de sugestões após importações.
- Declarações redundantes de eventos de ativação.

### Documentação contextual (Hover Documentation)

- Documentação contextual de 17 palavras reservadas da linguagem.
- Documentação das funções internas `view()`, `read()` e `write()`.
- Documentação de 47 funções nativas das bibliotecas `math` e `string`.
- Exibição de assinaturas e descrições das funções nativas.
- Documentação dos namespaces reconhecidos das bibliotecas importadas.
- Suporte a bibliotecas importadas com aliases.
- Destaque de sintaxe nas assinaturas exibidas pelo Hover.
- Reutilização dos metadados existentes do autocomplete.

### Assistência de parâmetros (Signature Help)

- Exibição de assinaturas durante chamadas de funções.
- Destaque do parâmetro atualmente selecionado.
- Ativação automática ao digitar parênteses de abertura e vírgulas.
- Suporte a funções nativas sem parâmetros.
- Suporte a funções internas com quantidade variável de argumentos.
- Reconhecimento de chamadas de funções aninhadas.
- Tratamento de vírgulas dentro de strings e arrays.
- Reconhecimento de caracteres de escape dentro de strings.
- Suporte a bibliotecas importadas com aliases.
- Ativação manual utilizando `Ctrl + Shift + Espaço`.

### Autocomplete de símbolos personalizados

- Reconhecimento de variáveis declaradas com `create`.
- Reconhecimento de funções declaradas com `function`.
- Extração dos nomes dos parâmetros de funções personalizadas.
- Preenchimento automático de argumentos das funções.
- Campos editáveis para argumentos.
- Navegação entre parâmetros utilizando a tecla Tab.
- Priorização de símbolos personalizados nas sugestões.
- Reconhecimento de declarações anteriores à posição do cursor.
- Exclusão de declarações encontradas dentro de comentários e strings
  fechadas.
- Integração com o provedor existente de autocomplete das bibliotecas
  nativas.

### Arquitetura

- Introdução do arquivo `src/providers/hoverProvider.js`.
- Introdução do arquivo `src/providers/signatureHelpProvider.js`.
- Introdução do arquivo `src/utils/symbols.js` para reconhecimento de
  símbolos.
- Introdução do arquivo `src/utils/functionCalls.js` para análise de
  chamadas de funções.
- Centralização do reconhecimento de importações em `src/utils/imports.js`.
- Introdução dos metadados de assinaturas em `src/data/signatures.js`.
- Compartilhamento de metadados da linguagem e das bibliotecas entre
  os provedores.
- Registro do Hover e do Signature Help utilizando a API nativa do
  Visual Studio Code.
- Preservação da arquitetura existente do provedor de autocomplete.
- Ausência de novas dependências externas de execução.
- Nenhuma alteração no interpretador Hurtip.

### Testes e validação

- Aprovação de 13 verificações automatizadas de reconhecimento de
  chamadas de funções.
- Validação da identificação do parâmetro ativo.
- Validação do reconhecimento de chamadas de funções aninhadas.
- Validação do tratamento de strings e arrays nos argumentos.
- Validação do reconhecimento de variáveis e funções personalizadas.
- Validação da extração dos parâmetros de funções.
- Validação da exclusão de declarações dentro de comentários e strings
  fechadas.
- Validação da sintaxe JavaScript utilizando `node --check`.
- Validação das alterações utilizando `git diff --check`.
- Testes manuais de Hover e autocomplete no Visual Studio Code.
- Empacotamento e instalação local da extensão no formato VSIX.

### Limitações conhecidas

- Reconhecimento de símbolos baseado em análise textual.
- Ausência de análise semântica completa dos escopos.
- Parâmetros locais de funções ainda não são sugeridos individualmente.
- Declarações posteriores à posição do cursor não são incluídas no
  autocomplete de símbolos.
- Possibilidade de sugestões duplicadas em situações de shadowing.
- Possibilidade de exibição do Hover dentro de comentários ou strings.
- Metadados simplificados para assinaturas das funções internas.
- Hover e Signature Help de funções personalizadas ainda não disponíveis.
- As verificações automatizadas ainda não constituem uma suíte permanente
  de testes.
- A extensão não realiza validação de tipos ou argumentos em tempo de
  execução.

## [0.3.0]

### Adicionado

- Destaque de sintaxe para as funções `read()` e `write()`.
- Suporte ao destaque de notação científica.
- Documentação da extensão em português brasileiro.
- Links para a documentação do Hurtip Learning.
- Integração com GitHub Sponsors.
- Licenças e avisos de direitos autorais de terceiros.

### Alterado

- Atualização do destaque de sintaxe para Hurtip v0.1.0-alpha.3.
- Melhorias no destaque de declarações de variáveis e funções.
- Melhorias no destaque de condicionais e loops.
- Melhorias no destaque de operadores aritméticos, relacionais e lógicos.
- Melhorias no destaque de importações de módulos e aliases.
- Melhorias no destaque de arrays e propriedades.
- Melhorias no destaque de valores booleanos.
- Atualização da configuração da linguagem.
- Melhorias no fechamento automático de colchetes, chaves e aspas.
- Atualização dos links oficiais do repositório e da documentação.
- Atualização dos metadados e da apresentação no Marketplace.
- Melhorias na documentação e no empacotamento da extensão.

## [0.2.0]

### Adicionado

- Identidade visual oficial da Hurtip.
- Ícone da extensão para o Visual Studio Code Marketplace.
- Palavras-chave para descoberta da extensão.

### Alterado

- Atualização dos ícones dos arquivos Hurtip.
- Atualização do tema de ícones Seti + Hurtip.
- Melhorias no empacotamento da extensão.
- Melhorias na apresentação no Marketplace.

## [0.1.0]

### Adicionado

- Suporte inicial à linguagem Hurtip.
- Destaque de sintaxe para arquivos `.hurtip`.
- Configuração da linguagem.
- Tema de ícones de arquivos Seti + Hurtip.
