Este documento descreve as estruturas implementadas para a primeira 
entrega do projeto, contendo a especificação dos arquivos e as 
instruções para compilação e execução.

1. O QUE FOI FEITO
- Manipulação de Arquivos: Implementação da abertura segura e validação 
  do arquivo de entrada ("README.txt").
- Leitura de Strings: Captura de fluxo de texto palavra por palavra.
- Tratamento de Texto: 
    * Conversão de todos os caracteres para minúsculas (std::tolower).
    * Remoção de sinais de pontuação (std::ispunct) com ajuste dinâmico 
      de índice para tratar pontuações consecutivas.
    * Preservação de hífens ('-'), tratando palavras compostas de acordo 
      com a especificação.
    * Descarte de strings vazias ou formadas apenas por pontuação.
- Interface Genérica: Criação da classe abstrata 'Dictionary' 
  usando C++ Templates, estabelecendo o contrato para as futuras 
  estruturas de dados (AVL, Rubro-Negra e Tabelas Hash).
- Otimização do Método de Busca: O método 'get' foi projetado para retornar 
  um ponteiro para o valor (V*), permitindo verificar a existência 
  (retornando nullptr se não encontrado) e modificar o valor diretamente 
  na memória de forma eficiente.

2. COMO EXECUTAR O PROJETO
Para testar a execução desta primeira etapa, siga os passos abaixo:

1. Certifique-se de ter um arquivo de texto chamado "README.txt" na mesma 
   pasta onde estão os arquivos "main.cpp" e "Dictionary.hpp".

2. Abra o terminal na pasta do projeto e compile utilizando um compilador C++:
   g++ main.cpp -o programa

3. Execute o programa gerado:
   - No Linux/macOS: ./programa
   - No Windows: programa.exe