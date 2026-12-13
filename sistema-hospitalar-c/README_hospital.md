# Sistema Hospitalar em C

Sistema de gerenciamento hospitalar em linguagem C, executado no terminal, para cadastrar **médicos**, **pacientes** e **consultas**. Os dados ficam salvos em arquivos binários (`.dat`), então continuam disponíveis depois que o programa é fechado.

Projeto desenvolvido na disciplina de **Lógica de Programação**, no curso de **Engenharia de Computação**.

## Funcionalidades

Para médicos, pacientes e consultas, o sistema oferece:

- **Inclusão:** cadastra um novo registro com id gerado automaticamente.
- **Alteração:** edita os dados de um registro a partir do id.
- **Exclusão:** remove um registro a partir do id.
- **Pesquisa:** busca um registro pelo id.
- **Listagem:** mostra todos os registros cadastrados.

Também há um menu de **relatórios**:

1. Consultas agendadas de um paciente.
2. Consultas agendadas de um médico.
3. Pacientes atendidos por especialidade.

### Regras do sistema

- Os ids são gerados automaticamente (maior id existente + 1).
- Ao agendar uma consulta, o sistema confere se o id do médico e o id do paciente existem.
- Ao excluir um médico ou um paciente, as consultas ligadas a ele também são excluídas.
- Alterações e exclusões usam um arquivo intermediário e um backup (`.bak`), para que o arquivo original não seja perdido se ocorrer algum erro.
- Os arquivos `.dat` são criados automaticamente na primeira execução.

## Estrutura do projeto

```
sistema-hospitalar-c/
├── src/
│   ├── Hospital.c       # Programa principal (menus, cadastros, relatórios)
│   ├── receb_text.c     # Função LerTexto: leitura de texto com tamanho dinâmico
│   └── receb_text.h     # Cabeçalho da função LerTexto
├── .gitignore
└── README.md
```

## Como compilar e executar

É necessário ter um compilador C instalado, como o [GCC](https://gcc.gnu.org/).

```bash
# Compilar (a partir da pasta raiz do projeto)
gcc src/Hospital.c src/receb_text.c -o sistema

# Executar (Linux/macOS)
./sistema

# Executar (Windows)
sistema.exe
```

Os arquivos `medicos.dat`, `paciente.dat` e `consulta.dat` são criados na pasta em que o programa for executado.

## Como usar

Ao iniciar, o sistema mostra o menu principal:

```
Menu principal:
1 - Consulta
2 - Paciente
3 - Medico
4 - Relatorios
5 - Sair
```

As opções 1, 2 e 3 abrem um submenu com **Inclusão, Alteração, Exclusão, Pesquisa e Listar**. A opção 4 abre os relatórios.

Ao incluir uma consulta, as datas e horários são digitados separados por espaço:

```
Digite a data da consulta - Exemplo: (ano mes dia)
2026 12 15
Digite o horario da consulta - Exemplo: (horas minutos)
14 30
```

## Conceitos praticados

- Structs (`Medico`, `Paciente` e `Consulta`)
- Alocação dinâmica de memória (`malloc`, `realloc`, `free`)
- Leitura e escrita de arquivos binários (`fread`, `fwrite`)
- Modularização com arquivo de cabeçalho (`.h`)
- Validação de entrada e limpeza de buffer
- Atualização segura de arquivos com backup

## Formato dos arquivos de dados

Os textos são gravados com o tamanho antes do conteúdo.

| Arquivo | Formato de cada registro |
|---|---|
| `medicos.dat` | `id` · tamanho e `nome` · tamanho e `especialidade` |
| `paciente.dat` | `id` · tamanho e `nome` · tamanho e `identidade` · tamanho e `endereço` · tamanho e `sexo` · tamanho e `telefone` |
| `consulta.dat` | `número` · `id do médico` · `id do paciente` · `ano` · `mês` · `dia` · `hora` · `minuto` · `duração` |

## Autor

**Juan Tiago Barbosa da Silva**
GitHub: [@JuanTiagoBS](https://github.com/JuanTiagoBS)
