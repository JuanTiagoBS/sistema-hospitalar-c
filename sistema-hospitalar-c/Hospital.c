// Bibliotecas
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include "receb_text.h"

// Tipos de dados
typedef struct{
    int id;
    char *nome;
    char *espec;
}Medico;

typedef struct{
    int id;
    char *nome;
    char *identidade;
    char *end;
    char *telef;
    char *sexo;
}Paciente;

typedef struct{
    int num;
    int id_medico;
    int id_paciente;
    int ini_hora;
    int ini_min;
    int duracao;
    int dia;
    int mes;
    int ano;
}Consulta;

//prototipos das funcoes
int Inclusao(char tip); //incluir no banco
int Modificar_BancoDados(char tip, char acao); //Excluir do banco / alterar
int Pesquisa(char tip); //Pesquisar no banco pelo id
int Menu(); //Menu geral
int Sub_Menu(char tipo); //Menu com as funcionabilidades
int Menu_relatorio(); //Menu do relatorio
int Consultas_paciente(int id_paciente); //Verificando as consultas para cada paciente
int Consultas_medico(int id_medico); //Verificando as consultas de cada medico
int Pacientes_especialidade(); //Verificando os pacientes de cada especialidade

//prototipos das funcoes - auxiliares
int Criar_arquivo(); //Criacao de arquivos
char *Extrair_texto(FILE *arq); //Extrair texto dos arquivos
int Leitura_arq(char tip); //leitura dos arquivos
int GerarId(char tip); //Geracão de id
int LerMedico(FILE *arq, Medico *ob); //Lendo os dados em medico
int LerPaciente(FILE *arq, Paciente *ob); //Lendo os dados em paciente
int LerConsulta(FILE *arq, Consulta *ob); //Lendo os dados em consulta
int GravarConsulta(FILE *arq, Consulta *ob);
int IdExiste(char tipo, int id);
int Entrada_limpezaBuffer(void *entrada, char tipo); //Limpando o buffer e recebendo char/int
int Entrada_multiplosInteiros(int *valores, int quantidade);
int Listar_especialidades(char ***especialidades); //Listando as especialidades cadastradas
int Id_medico_PorEspecialidade(int **id_medicos, char *especialidade); //salvando o id de todos os medicos com aquela especialidade

// Main
int main(){
    if(Criar_arquivo()){
        while (Menu());
        printf("Sistema finalizado.\n");
    }
    return 0;
}

//Menu principal
int Menu(){
    int op;
    printf( "Menu principal:\n"
            "1 - Consulta\n"
            "2 - Paciente\n"
            "3 - Medico\n"
            "4 - Relatorios\n"
            "5 - Sair\n"
            "Escolha uma opcao: ");
    Entrada_limpezaBuffer(&op, 'i');

    switch (op)
    {
    case 1:{
        /* Consulta */
        Sub_Menu('c');
        break;
    }case 2:{
        /* Paciente */
        Sub_Menu('p');
        break;
    }case 3:{
        /* Medico */
        Sub_Menu('m');
        break;
    }case 4:
        /* Relatorios */
        Menu_relatorio();
        break;
    case 5:
        /* Sair */
        printf("Saindo do sistema...\n");
        return 0;
    default:
        printf("Opcao de entrada invalida, favor tentar novamente.\n");
        break;
    }
    return 1;
}

int Sub_Menu(char tipo){
    /* Menu com as opcoes de edicao dos dados - generico */
    int op;
    printf( "Escolha uma opcao:\n"
        "1 - Inclusao\n"
        "2 - Alteracao \n"
        "3 - Exclusão \n"
        "4 - Pesquisa \n"
        "5 - Listar \n"
        "Escolha uma opcao: ");
    Entrada_limpezaBuffer(&op, 'i');

    switch (op){
    case 1:
        /* Inclusao */
        Inclusao(tipo);
        break;
    case 2:
        /* Alteracao */
        Leitura_arq(tipo);
        Modificar_BancoDados(tipo, 'a');
        break;
    case 3:
        /* Exclusão */
        Leitura_arq(tipo);
        Modificar_BancoDados(tipo, 'e');
        break;
    case 4:
        /* Pesquisa */
        Pesquisa(tipo);
        break;
    case 5:
        /* Listar */
        Leitura_arq(tipo);
        break;
    default:
        printf("Entrada invalida.\n");
        return 1;
    }
    return 0;
}

int Menu_relatorio(){
    int op;
    printf( "Escolha uma opcao:\n"
        "1 -  Lista de consultas agendadas para o paciente.\n"
        "2 - Lista de consultas agendadas para o médico.\n"
        "3 - Lista de pacientes por especialidade.\n"
        "Escolha uma opcao: ");
    Entrada_limpezaBuffer(&op, 'i');
    switch (op){
    case 1:{
        /* Consultas com o id do paciente */
        int id;
        printf("Digite o id do paciente:\n");
        Entrada_limpezaBuffer(&id, 'i');
        Consultas_paciente(id);
        break;
    }case 2:{
        /* Consultas com o id do medico */
        int id;
        printf("Digite o id do medico:\n");
        Entrada_limpezaBuffer(&id, 'i');
        Consultas_medico(id);
        break;
    }case 3:{
        /* Consultar os pacientes em cada especialidade */
        Pacientes_especialidade();
        break;
    }default:
        break;
    }
    return 0;
}

int Entrada_limpezaBuffer(void *entrada, char tipo){
    int caractere;
    //Lendo inteiro
    if(tipo == 'i'){
        if(scanf("%d", (int *)entrada) != 1){
            while((caractere = getchar()) != '\n' && caractere != EOF){}
            return 0;
        }
    }
    //Lendo char
    else if(tipo == 'c'){
        if(scanf(" %c", (char *)entrada) != 1){
            while((caractere = getchar()) != '\n' && caractere != EOF){}
            return 0;
        }
    }
    // Limpa o buffer após leitura válida
    while((caractere = getchar()) != '\n' && caractere != EOF){}
    return 1;
}

int Entrada_multiplosInteiros(int *valores, int quantidade){
    int caractere;
    for(int i = 0; i < quantidade; i++){
        if(scanf("%d", &valores[i]) != 1){
            while((caractere = getchar()) != '\n' && caractere != EOF){}
            return 0;
        }
    }
    while((caractere = getchar()) != '\n' && caractere != EOF){}
    return 1;
}

int Criar_arquivo(){
    FILE *arq1 = fopen("medicos.dat", "rb");
    FILE *arq2 = fopen("paciente.dat", "rb");
    FILE *arq3 = fopen("consulta.dat", "rb");

    if(arq1 == NULL){
        arq1 = fopen("medicos.dat", "wb");
        if(arq1 == NULL){
            printf("Nao foi possivel abrir ou criar o arquivo de medicos.dat\n");
            if (arq2 != NULL) fclose(arq2);
            if (arq3 != NULL) fclose(arq3);
            return 0;
        }
    }
    if(arq2 == NULL){
        arq2 = fopen("paciente.dat", "wb");
        if(arq2 == NULL){
            printf("Nao foi possivel abrir ou criar o arquivo de paciente.dat\n");
            fclose(arq1);
            if (arq3 != NULL) fclose(arq3);
            return 0;
        }
    }
    if(arq3 == NULL){
        arq3 = fopen("consulta.dat", "wb");
        if(arq3 == NULL){
            printf("Nao foi possivel abrir ou criar o arquivo de consulta.dat\n");
            fclose(arq1);
            fclose(arq2);
            return 0;
        }
    }
    fclose(arq1);
    fclose(arq2);
    fclose(arq3);
    return 1;
}

int Inclusao(char tip){
    switch (tip)
    {
    case 'm':{
        /* Incluir medico */
        FILE *arq = fopen("medicos.dat", "ab");
        if(arq == NULL){
            printf("Não foi possivel abrir o arquivo medicos.dat\n");
            return 0;
        }
        Medico ob;

        ob.id = GerarId('m');
        ob.nome = NULL;
        ob.espec = NULL;

        printf("Digite o nome do medico: ");
        ob.nome = LerTexto();
        if(ob.nome == NULL){
            printf("Não foi possivel salvar o nome\n");
            fclose(arq);
            free(ob.nome);
            return 0;
        }
        printf("Digite a especialidade do medico: ");
        ob.espec = LerTexto();
        if(ob.espec == NULL){
            printf("Não foi possivel salvar a especialidade\n");
            fclose(arq);
            free(ob.nome);
            return 0;
        }
        size_t tmh_nome = strlen(ob.nome);
        size_t tmh_espec = strlen(ob.espec);

        //Salvando os dados
        // [ id (int) ][ tmh_nome (size_t) ][ nome (tmh_nome bytes) ][ tmh_espec (size_t) ][ espec (tmh_espec bytes) ]
        if(fwrite(&ob.id, sizeof(int), 1, arq) != 1 ||
           fwrite(&tmh_nome, sizeof(size_t), 1, arq) != 1 ||
           fwrite(ob.nome, sizeof(char), tmh_nome, arq) != tmh_nome ||
           fwrite(&tmh_espec, sizeof(size_t), 1, arq) != 1 ||
           fwrite(ob.espec, sizeof(char), tmh_espec, arq) != tmh_espec){
            printf("Nao foi possivel gravar os dados do medico.\n");
            fclose(arq);
            free(ob.espec);
            free(ob.nome);
            return 0;
        }
        fclose(arq);
        free(ob.espec);
        free(ob.nome);
        printf("Medico incluido com sucesso!\n");
        break;
    }
    case 'p':{
        /* Incluir paciente */
        FILE *arq = fopen("paciente.dat", "ab");
        if(arq == NULL){
            printf("Não foi possivel abrir o arquivo paciente.dat\n");
            return 0;
        }
        Paciente ob;

        ob.id = GerarId('p');
        ob.nome = NULL;
        ob.telef = NULL;
        ob.end = NULL;
        ob.sexo = NULL;
        ob.identidade = NULL;

        printf("Digite o nome do paciente: ");
        ob.nome = LerTexto();
        if(ob.nome == NULL){
            printf("Não foi possivel salvar o nome\n");
            fclose(arq);
            free(ob.nome);
            return 0;
        }
        printf("Digite a identidade do paciente: ");
        ob.identidade = LerTexto();
        if(ob.identidade == NULL){
            printf("Não foi possivel salvar a identidade\n");
            fclose(arq);
            free(ob.nome);
            return 0;
        }
        printf("Digite o telefone do paciente: ");
        ob.telef = LerTexto();
        if(ob.telef == NULL){
            printf("Não foi possivel salvar o telefone\n");
            fclose(arq);
            free(ob.nome);
            free(ob.identidade);
            return 0;
        }
        printf("Digite o endereco do paciente: ");
        ob.end = LerTexto();
        if(ob.end == NULL){
            printf("Não foi possivel salvar o endereco\n");
            fclose(arq);
            free(ob.nome);
            free(ob.identidade);
            free(ob.telef);
            return 0;
        }
        printf("Digite o sexo do paciente: ");
        ob.sexo = LerTexto();
        if(ob.sexo == NULL){
            printf("Não foi possivel salvar o sexo\n");
            fclose(arq);
            free(ob.nome);
            free(ob.identidade);
            free(ob.telef);
            free(ob.end);
            return 0;
        }
        //Salvando os dados
        size_t tmh_nome = strlen(ob.nome);
        size_t tmh_end = strlen(ob.end);
        size_t tmh_sexo = strlen(ob.sexo);
        size_t tmh_ident = strlen(ob.identidade);
        size_t tmh_telef = strlen(ob.telef);

        if(fwrite(&ob.id, sizeof(int), 1, arq) != 1 ||
           fwrite(&tmh_nome, sizeof(size_t), 1, arq) != 1 ||
           fwrite(ob.nome, sizeof(char), tmh_nome, arq) != tmh_nome ||
           fwrite(&tmh_ident, sizeof(size_t), 1, arq) != 1 ||
           fwrite(ob.identidade, sizeof(char), tmh_ident, arq) != tmh_ident ||
           fwrite(&tmh_end, sizeof(size_t), 1, arq) != 1 ||
           fwrite(ob.end, sizeof(char), tmh_end, arq) != tmh_end ||
           fwrite(&tmh_sexo, sizeof(size_t), 1, arq) != 1 ||
           fwrite(ob.sexo, sizeof(char), tmh_sexo, arq) != tmh_sexo ||
           fwrite(&tmh_telef, sizeof(size_t), 1, arq) != 1 ||
           fwrite(ob.telef, sizeof(char), tmh_telef, arq) != tmh_telef){
            printf("Nao foi possivel gravar os dados do paciente.\n");
            fclose(arq);
            free(ob.end);
            free(ob.identidade);
            free(ob.nome);
            free(ob.sexo);
            free(ob.telef);
            return 0;
        }
        fclose(arq);
        free(ob.end);
        free(ob.identidade);
        free(ob.nome);
        free(ob.sexo);
        free(ob.telef);
        printf("Paciente incluido com sucesso!\n");
        break;
    }
    case 'c':{
        /* Incluir consulta */
        int medico_encontrado = 0;
        int paciente_encontrado = 0;
        Consulta ob;

        FILE *arq_consulta = fopen("consulta.dat", "ab");
        FILE *arq_med = fopen("medicos.dat", "rb");
        FILE *arq_pac = fopen("paciente.dat", "rb");

        if(arq_consulta == NULL || arq_med == NULL || arq_pac == NULL){
            printf("Não foi possivel abrir o arquivo.\n");
            return 0;
        }
        
        Medico med;
        Paciente pac;
        ob.num = GerarId('c');
        printf("Digite o id do medico:\n");
        Entrada_limpezaBuffer(&ob.id_medico, 'i');
        while (LerMedico(arq_med, &med)){
            /* Percorrendo e vendo se encontra o id do medico no banco dos medicos */
            if(med.id == ob.id_medico){
                medico_encontrado = 1;
            }
            free(med.nome);
            free(med.espec);
        }
        printf("Digite o id do paciente:\n");
        Entrada_limpezaBuffer(&ob.id_paciente, 'i');
        while (LerPaciente(arq_pac, &pac)){
            /* Percorrendo e vendo se encontra o id do paciente no banco de pacientes */
            if(pac.id == ob.id_paciente){
                paciente_encontrado = 1;
            }
            free(pac.nome);
            free(pac.identidade);
            free(pac.end);
            free(pac.sexo);
            free(pac.telef);
        }
        //verificando se encontrou os id
        if(!medico_encontrado || !paciente_encontrado){
            printf("ID do medico ou do paciente não encontrado no banco de dados!\n");
            fclose(arq_consulta); fclose(arq_med); fclose(arq_pac);
            return 0;
        }

        printf("Digite a data da consulta - Exemplo: (ano mes dia)\n");
        int data[3];
        if(!Entrada_multiplosInteiros(data, 3)){
            printf("Entrada invalida. Digite ano mes dia separados por espacos.\n");
            fclose(arq_consulta); fclose(arq_med); fclose(arq_pac);
            return 0;
        }
        ob.ano = data[0];
        ob.mes = data[1];
        ob.dia = data[2];
        
        printf("Digite o horario da consulta - Exemplo: (horas minutos)\n");
        int horario[2];
        if(!Entrada_multiplosInteiros(horario, 2)){
            printf("Entrada invalida. Digite horas e minutos separados por espacos.\n");
            fclose(arq_consulta); fclose(arq_med); fclose(arq_pac);
            return 0;
        }
        ob.ini_hora = horario[0];
        ob.ini_min = horario[1];

        printf("Digite a duracao da consulta:\n");
        Entrada_limpezaBuffer(&ob.duracao, 'i');

        if(!GravarConsulta(arq_consulta, &ob)){
            printf("Nao foi possivel gravar os dados da consulta.\n");
            fclose(arq_consulta); fclose(arq_med); fclose(arq_pac);
            return 0;
        }
        fclose(arq_consulta); fclose(arq_med); fclose(arq_pac);
        break;
    }
    default:
        return 0;
    }
    return 1;
}

/*Funcao para alocar o texto extraido do arquivo*/
char *Extrair_texto(FILE *arq){
    size_t tmh;

    if(fread(&tmh, sizeof(size_t), 1, arq) != 1){
        return 0;
    }
    char *texto = malloc(tmh + 1);
    if(texto == NULL){
        return 0;
    }
    if(fread(texto, sizeof(char), tmh, arq) != tmh){
        free(texto);
        return 0;
    }
    texto[tmh] = '\0';
    return texto;
}

int LerMedico(FILE *arq, Medico *ob){
    ob -> nome = NULL;
    ob -> espec = NULL;

    //condicao de parada
    if(fread(&ob->id, sizeof(int), 1, arq) != 1){
        return 0;
    }
    ob->nome = Extrair_texto(arq);
    if(ob->nome == NULL){
        return 0;
    }
    ob->espec = Extrair_texto(arq);
    if(ob->espec == NULL){
        free(ob->nome);
        ob->nome = NULL;
        return 0;
    }
    return 1;
}

int LerPaciente(FILE *arq, Paciente *ob){
    ob -> nome = NULL;
    ob -> identidade = NULL;
    ob -> end = NULL;
    ob -> sexo = NULL;
    ob -> telef = NULL;

    if(fread(&ob -> id, sizeof(int), 1, arq) != 1){
        return 0;
    }
    ob -> nome = Extrair_texto(arq);
    if(ob -> nome == NULL){
        return 0;
    }
    ob -> identidade = Extrair_texto(arq);
    if(ob -> identidade == NULL){
        free(ob->nome);
        ob->nome = NULL;
        return 0;
    }
    ob -> end = Extrair_texto(arq);
    if(ob -> end == NULL){
        free(ob->nome);
        ob->nome = NULL;
        free(ob->identidade);
        ob->identidade = NULL;
        return 0;
    }
    ob -> sexo = Extrair_texto(arq);
    if(ob -> sexo == NULL){
        free(ob->nome);
        ob->nome = NULL;
        free(ob->identidade);
        ob->identidade = NULL;
        free(ob->end);
        ob->end = NULL;
        return 0;
    }
    ob -> telef = Extrair_texto(arq);
    if(ob -> telef == NULL){
        free(ob->nome);
        ob->nome = NULL;
        free(ob->identidade);
        ob->identidade = NULL;
        free(ob->end);
        ob->end = NULL;
        free(ob->sexo);
        ob->sexo = NULL;
        return 0;
    }
    return 1;
}

int LerConsulta(FILE *arq, Consulta *ob){
    if(fread(&ob -> num, sizeof(int), 1, arq) != 1 ||
       fread(&ob -> id_medico, sizeof(int), 1, arq) != 1 ||
       fread(&ob -> id_paciente, sizeof(int), 1, arq) != 1 ||
       fread(&ob -> ano, sizeof(int), 1, arq) != 1 ||
       fread(&ob -> mes, sizeof(int), 1, arq) != 1 ||
       fread(&ob -> dia, sizeof(int), 1, arq) != 1 ||
       fread(&ob -> ini_hora, sizeof(int), 1, arq) != 1 ||
       fread(&ob -> ini_min, sizeof(int), 1, arq) != 1 ||
       fread(&ob -> duracao, sizeof(int), 1, arq) != 1){
        return 0;
    }
    return 1;
}

int GravarConsulta(FILE *arq, Consulta *ob){
    return fwrite(&ob->num, sizeof(int), 1, arq) == 1 &&
           fwrite(&ob->id_medico, sizeof(int), 1, arq) == 1 &&
           fwrite(&ob->id_paciente, sizeof(int), 1, arq) == 1 &&
           fwrite(&ob->ano, sizeof(int), 1, arq) == 1 &&
           fwrite(&ob->mes, sizeof(int), 1, arq) == 1 &&
           fwrite(&ob->dia, sizeof(int), 1, arq) == 1 &&
           fwrite(&ob->ini_hora, sizeof(int), 1, arq) == 1 &&
           fwrite(&ob->ini_min, sizeof(int), 1, arq) == 1 &&
           fwrite(&ob->duracao, sizeof(int), 1, arq) == 1;
}

int IdExiste(char tipo, int id){
    const char *nome_arquivo;
    FILE *arq;
    int encontrado = 0;

    if(tipo == 'm'){
        nome_arquivo = "medicos.dat";
    }else if(tipo == 'p'){
        nome_arquivo = "paciente.dat";
    }else{
        return 0;
    }

    arq = fopen(nome_arquivo, "rb");
    if(arq == NULL){
        printf("Não foi possivel abrir o arquivo %s\n", nome_arquivo);
        return 0;
    }

    if(tipo == 'm'){
        Medico ob;
        while(LerMedico(arq, &ob)){
            if(ob.id == id){
                encontrado = 1;
            }
            free(ob.nome);
            free(ob.espec);
            if(encontrado){
                break;
            }
        }
    }else{
        Paciente ob;
        while(LerPaciente(arq, &ob)){
            if(ob.id == id){
                encontrado = 1;
            }
            free(ob.nome);
            free(ob.identidade);
            free(ob.end);
            free(ob.sexo);
            free(ob.telef);
            if(encontrado){
                break;
            }
        }
    }

    fclose(arq);
    return encontrado;
}

int Leitura_arq(char tip){
    int qtd = 0;

    switch (tip)
    {
    case 'm':{
        /* Medico */
        Medico ob;

        FILE *arq = fopen("medicos.dat","rb");
        if(arq == NULL){
            printf("Não foi possivel abrir o arquivo medicos.dat\n");
            return 0;
        }
        while(LerMedico(arq, &ob) == 1){
            printf("\n------------------\n");
            printf("Id: %d\n", ob.id);
            printf("Nome: %s\n", ob.nome);
            printf("Especialidade: %s\n", ob.espec);

            free(ob.nome);
            free(ob.espec);
            qtd ++;
        }

        fclose(arq);
        break;
    }
    case 'p':{
        /* Paciente */
        Paciente ob;

        FILE *arq = fopen("paciente.dat","rb");
        if(arq == NULL){
            printf("Não foi possivel abrir o arquivo paciente.dat\n");
            return 0;
        }
        while (LerPaciente(arq, &ob)){
            printf("\n------------------\n");
            printf("Id: %d\n", ob.id);
            printf("Nome: %s\n", ob.nome);
            printf("Identidade: %s\n", ob.identidade);
            printf("Endereco: %s\n", ob.end);
            printf("Sexo: %s\n", ob.sexo);
            printf("Telefone: %s\n", ob.telef);

            free(ob.nome);
            free(ob.identidade);
            free(ob.end);
            free(ob.sexo);
            free(ob.telef);
            qtd ++;
        }

        fclose(arq);
        break;
    }
    case 'c':{
        /* Consulta */
        Consulta ob;

        FILE *arq = fopen("consulta.dat", "rb");
        if(arq == NULL){
            printf("Não foi possivel abrir o arquivo consulta.dat\n");
            return 0;
        }
        while (LerConsulta(arq, &ob)){
            printf("\n------------------\n");
            printf("id da consulta: %d\n", ob.num);
            printf("Id do medico: %d, id do paciente: %d\n", ob.id_medico, ob.id_paciente);
            printf("Data: %02d/%02d/%04d\n", ob.dia, ob.mes, ob.ano);
            printf("Horario de inicio: %02d:%02d\n", ob.ini_hora, ob.ini_min);
            printf("Duracao: %d minutos\n", ob.duracao);
            qtd ++;
        }
        fclose(arq);
        break;
    }
    default:
        return 0;
    }
    if(qtd == 0){
        printf("\nBanco de pacientes vazio!\n");
    }else{
        printf("\nQuantidade de pacientes no banco: %d\n", qtd);
    }
    return 1;
}

int GerarId(char tip){
    int maior_id = 0;

    switch (tip)
    {
    case 'm':{
        /* Gerar Id do medico */
        Medico ob;
        FILE *arq = fopen("medicos.dat", "rb");

        if(arq == NULL){
            printf("Não foi possivel abrir o arquivo medicos.dat\n");
            return 0;
        }
        while(LerMedico(arq, &ob)){
            if(maior_id < ob.id){
                maior_id = ob.id;
            }
            free(ob.nome);
            free(ob.espec);
        }
        fclose(arq);
        break;
    }case 'p':{
        /* Gerar Id do paciente */
        Paciente  ob;

        FILE *arq = fopen("paciente.dat", "rb");
        if(arq == NULL){
            printf("Não foi possivel abrir o arquivo paciente.dat\n");
            return 0;
        }
        while(LerPaciente(arq, &ob)){
            if(maior_id < ob.id){
                maior_id = ob.id;
            }
            free(ob.end);
            free(ob.identidade);
            free(ob.nome);
            free(ob.sexo);
            free(ob.telef);
        }
        fclose(arq);
        break;
    }case 'c':{
        /* Gerar Id da consulta */
        Consulta ob;

        FILE *arq = fopen("consulta.dat", "rb");
        if(arq == NULL){
            printf("Não foi possivel abrir o arquivo consulta.dat\n");
            return 0;
        }
        while(LerConsulta(arq, &ob)){
            if(maior_id < ob.num){
                maior_id = ob.num;
            }
        }
        fclose(arq);
        break;
    }
    default:
        return 0;
    }
    return (maior_id + 1);
}

int Modificar_BancoDados(char tip, char acao){
    int id_modificar;
    int achou = 0;
    int erro = 0;

    switch (tip)
    {
    case 'm':{
        /* Modificar medico */
        Medico ob;

        if(acao == 'e'){
            printf("Digite o Id que deseja exluir: \n");
            Entrada_limpezaBuffer(&id_modificar, 'i');
        }else{
            printf("Digite o Id que deseja alterar: \n");
            Entrada_limpezaBuffer(&id_modificar, 'i');
        }

        FILE *arq_temp = fopen("intermediario.dat", "wb");
        if(arq_temp == NULL){
            printf("Não foi possivel abrir o arquivo intermediario.dat\n");
            return 0;
        }
        FILE *arq_orig = fopen("medicos.dat", "rb");
        if(arq_orig == NULL){
            printf("Não foi possivel abrir o arquivo medicos.dat\n");
            fclose(arq_temp);
            remove("intermediario.dat");
            return 0;
        }
        FILE *arq_consulta = fopen("consulta.dat", "rb");
        if(arq_consulta == NULL){
            printf("Não foi possivel abrir o arquivo consulta.dat\n");
            fclose(arq_temp); fclose(arq_orig);
            remove("intermediario.dat");
            return 0;
        }
        FILE *consulta_temp = fopen("consulta_temp.dat", "wb");
        if(consulta_temp == NULL){
            printf("Não foi possivel abrir o arquivo consulta_temp.dat\n");
            fclose(arq_temp); fclose(arq_orig); fclose(arq_consulta);
            remove("intermediario.dat");
            return 0;
        }
        while(LerMedico(arq_orig, &ob)){
            if(acao == 'e' && ob.id == id_modificar){
                printf("\n------------------\n");
                printf("Id: %d\n", ob.id);
                printf("Nome: %s\n", ob.nome);
                printf("Especialidade: %s\n", ob.espec);
                printf("\n------------------\n");
                achou++;
                Consulta ob_consulta;
                while(LerConsulta(arq_consulta, &ob_consulta)){
                    if(ob_consulta.id_medico == id_modificar){
                        printf("Consulta com id %d do medico %d foi excluida.\n", ob_consulta.num, ob_consulta.id_medico);
                    }else{
                        if(!GravarConsulta(consulta_temp, &ob_consulta)){
                            erro = 1;
                        }
                    }
                }
            }else if(acao == 'a' && ob.id == id_modificar){
                printf("\n------------------\n");
                printf("Id: %d\n", ob.id);
                printf("Nome: %s\n", ob.nome);
                printf("Especialidade: %s\n", ob.espec);
                printf("\n------------------\n");
                achou ++;

                free(ob.nome); ob.nome = NULL;
                free(ob.espec); ob.espec = NULL;

                printf("Digite o nome do medico: ");
                ob.nome = LerTexto();
                
                printf("Digite a especialidade do medico: ");
                ob.espec = LerTexto();

                if(ob.espec == NULL || ob.nome == NULL){
                    printf("Erro: Nao foi possivel salvar as alteracoes os dados do paciente.\n");
                    free(ob.espec); ob.espec = NULL;
                    free(ob.nome); ob.nome = NULL;
                    erro ++;
                }
            }
            if(!(acao == 'e' && ob.id == id_modificar)){
                size_t tmh_nome = strlen(ob.nome);
                size_t tmh_espec = strlen(ob.espec);

                if( fwrite(&ob.id, sizeof(int), 1, arq_temp) != 1 ||
                    fwrite(&tmh_nome, sizeof(size_t), 1, arq_temp) != 1 ||
                    fwrite(ob.nome, sizeof(char), tmh_nome, arq_temp) != tmh_nome ||
                    fwrite(&tmh_espec, sizeof(size_t), 1, arq_temp) != 1 ||
                    fwrite(ob.espec, sizeof(char), tmh_espec, arq_temp) != tmh_espec){
                    erro = 1;
                }
            }
            free(ob.nome);
            free(ob.espec);

            if(erro){
                break;
            }
        }
        fclose(arq_orig);
        fclose(arq_temp);
        fclose(arq_consulta);
        fclose(consulta_temp);

        if(erro){
            printf("Erro ao gravar. Nada foi alterado\n");
            remove("intermediario.dat"); remove("consulta_temp.dat");
            return 0;
        }
        if(achou == 0){
            printf("Id %d nao encontrado.\n", id_modificar);
            remove("intermediario.dat"); remove("consulta_temp.dat");
            return 0;
        }
        /*Criando um backpuk para evitar que o arquivo original seja excluido por erro*/
        if(rename("medicos.dat", "medicos.bak") != 0 || rename("consulta.dat", "consulta.bak") != 0){
            printf("Erro ao criar backup\n");
            remove("intermediario.dat"); remove("consulta_temp.dat");
            return 0;
        }
        if(rename("intermediario.dat", "medicos.dat") != 0 || rename("consulta_temp.dat", "consulta.dat") != 0){
            rename("medicos.bak", "medicos.dat");
            rename("consulta.bak", "consulta.dat");
            printf("Erro ao substituir arquivo\n");
            remove("intermediario.dat"); remove("consulta_temp.dat");
            return 0;
        }
        remove("medicos.bak");
        remove("consulta.bak");

        if(acao == 'e'){
            printf("Exclusao realizada com sucesso!\n");
        }else{
            printf("Alteracao realizada com sucesso!\n");
        }
        break;
    }case 'p':{
        /* Modificar paciente */
        Paciente ob;
        if(acao == 'e'){
            printf("Digite o Id que deseja exluir: \n");
            Entrada_limpezaBuffer(&id_modificar, 'i');
        }else{
            printf("Digite o Id que deseja alterar: \n");
            Entrada_limpezaBuffer(&id_modificar, 'i');
        }
        /*abrindo o banco de dados de paciente e criando sua copia*/
        FILE *arq_temp = fopen("intermediario.dat", "wb");
        if(arq_temp == NULL){
            printf("Não foi possivel abrir o arquivo intermediario.dat");
            return 0;
        }
        FILE *arq_orig = fopen("paciente.dat", "rb");
        if(arq_orig == NULL){
            printf("Não foi possivel abrir o arquivo paciente.dat");
            fclose(arq_temp);
            remove("intermediario.dat");
            return 0;
        }
        /*abrindo o banco de dados de consulta e criando sua copia*/
        FILE *consulta_temp = fopen("consulta_temp.dat", "wb");
        if(consulta_temp == NULL){
            fclose(arq_temp); fclose(arq_orig);
            printf("Não foi possivel abrir o arquivo consulta_temp.dat");
            return 0;
        }
        FILE *arq_consulta = fopen("consulta.dat", "rb");
        if(arq_consulta == NULL){
            fclose(consulta_temp); fclose(arq_temp); fclose(arq_orig);
            printf("Não foi possivel abrir o arquivo arq_consulta.dat");
            return 0;
        }

        while(LerPaciente(arq_orig, &ob)){
            if(acao == 'e' && ob.id == id_modificar){
                printf("\n------------------\n");
                printf("Id: %d\n", ob.id);
                printf("Nome: %s\n", ob.nome);
                printf("Identidade: %s\n", ob.identidade);
                printf("Endereco: %s\n", ob.end);
                printf("Sexo: %s\n", ob.sexo);
                printf("Telefone: %s\n", ob.telef);
                achou ++;
                Consulta ob_consulta;
                while(LerConsulta(arq_consulta, &ob_consulta)){
                    if(ob_consulta.id_paciente == id_modificar){
                        printf("Consulta com id %d do paciente %d foi excluida.\n", ob_consulta.num, ob_consulta.id_paciente);
                    }else{
                        if(!GravarConsulta(consulta_temp, &ob_consulta)){
                            erro ++;
                        }
                    }
                }
            }else if(acao == 'a' && ob.id == id_modificar){
                printf("\n------------------\n");
                printf("Id: %d\n", ob.id);
                printf("Nome: %s\n", ob.nome);
                printf("Identidade: %s\n", ob.identidade);
                printf("Endereco: %s\n", ob.end);
                printf("Sexo: %s\n", ob.sexo);
                printf("Telefone: %s\n", ob.telef);
                achou ++;

                free(ob.nome); ob.nome = NULL;
                free(ob.telef); ob.telef = NULL;
                free(ob.end); ob.end = NULL;
                free(ob.sexo); ob.sexo = NULL;
                free(ob.identidade); ob.identidade = NULL;

                printf("Digite o nome do paciente: ");
                ob.nome = LerTexto();
                
                printf("Digite a identidade do paciente: ");
                ob.identidade = LerTexto();
                
                printf("Digite o telefone do paciente: ");
                ob.telef = LerTexto();
                
                printf("Digite o endereco do paciente: ");
                ob.end = LerTexto();
                
                printf("Digite o sexo do paciente: ");
                ob.sexo = LerTexto();
                
                if (ob.nome == NULL || ob.identidade == NULL || ob.telef == NULL || ob.end == NULL || ob.sexo == NULL) {
                    printf("Erro: Nao foi possivel salvar as alteracoes os dados do paciente.\n");
                    free(ob.nome);
                    free(ob.identidade);
                    free(ob.telef);
                    free(ob.end);
                    free(ob.sexo);
                    erro ++;
                }
            }
            
            if(!(acao == 'e' && ob.id == id_modificar)){
                size_t tmh_nome = strlen(ob.nome);
                size_t tmh_ident = strlen(ob.identidade);
                size_t tmh_end = strlen(ob.end);
                size_t tmh_sexo = strlen(ob.sexo);
                size_t tmh_telef = strlen(ob.telef);

                if( fwrite(&ob.id, sizeof(int), 1, arq_temp) != 1 ||
                    fwrite(&tmh_nome, sizeof(size_t), 1, arq_temp) != 1 ||
                    fwrite(ob.nome, sizeof(char), tmh_nome, arq_temp) != tmh_nome ||
                    fwrite(&tmh_ident, sizeof(size_t), 1, arq_temp) != 1 ||
                    fwrite(ob.identidade, sizeof(char), tmh_ident, arq_temp) != tmh_ident ||
                    fwrite(&tmh_end, sizeof(size_t), 1, arq_temp) != 1 ||
                    fwrite(ob.end, sizeof(char), tmh_end, arq_temp) != tmh_end ||
                    fwrite(&tmh_sexo, sizeof(size_t), 1, arq_temp) != 1 ||
                    fwrite(ob.sexo, sizeof(char), tmh_sexo, arq_temp) != tmh_sexo ||
                    fwrite(&tmh_telef, sizeof(size_t), 1, arq_temp) != 1 ||
                    fwrite(ob.telef, sizeof(char), tmh_telef, arq_temp) != tmh_telef){
                        erro ++;
                    }
            }
            free(ob.nome);
            free(ob.identidade);
            free(ob.end);
            free(ob.sexo);
            free(ob.telef);

            if(erro){
                break;
            }
        }
        fclose(arq_orig);
        fclose(arq_temp);
        fclose(arq_consulta);
        fclose(consulta_temp);

        if(erro){
            printf("Erro ao gravar. Nada foi alterado\n");
            remove("intermediario.dat");
            remove("consulta_temp.dat");
            return 0;
        }
        if(achou == 0){
            printf("Id %d nao foi encontrado\n", id_modificar);
            remove("intermediario.dat");
            remove("consulta_temp.dat");
            return 0;
        }
        /*Criando um backpuk para evitar que o arquivo original seja excluido por erro*/
        if(rename("paciente.dat", "paciente.bak") != 0 || rename("consulta.dat", "consulta.bak") != 0){
            printf("Erro ao criar backup.\n");
            remove("intermediario.dat");
            remove("consulta_temp.dat");
            return 0;
        }
        if(rename("intermediario.dat", "paciente.dat") != 0 || rename("consulta_temp.dat", "consulta.dat") != 0){
            rename("paciente.bak", "paciente.dat");
            rename("consulta.bak", "consulta.dat");
            printf("Erro ao substituir arquivo.\n");
            remove("intermediario.dat");
            remove("consulta_temp.dat");
            return 0;
        }
        remove("paciente.bak");
        remove("consulta.bak");

        if(acao == 'e'){
            printf("Exclusao realizada com sucesso!\n");
        }else{
            printf("Alteracao realizada com sucesso!\n");
        }
        break;
    }case 'c':{
        /* Modificar consulta */
        Consulta ob;
        if(acao == 'e'){
            printf("Digite o Id que deseja exluir: \n");
            Entrada_limpezaBuffer(&id_modificar, 'i');
        }else{
            printf("Digite o Id que deseja alterar: \n");
            Entrada_limpezaBuffer(&id_modificar, 'i');
        }

        FILE *arq_temp = fopen("intermediario.dat", "wb");
        if(arq_temp == NULL){
            printf("Não foi possivel abrir o arquivo intermediario.dat");
            return 0;
        }
        FILE *arq_orig = fopen("consulta.dat", "rb");
        if(arq_orig == NULL){
            printf("Não foi possivel abrir o arquivo consulta.dat");
            fclose(arq_temp);
            remove("intermediario.dat");
            return 0;
        }

        while (LerConsulta(arq_orig, &ob)){
            if(acao == 'e' && ob.num == id_modificar){
                printf("\n------------------\n");
                printf("Id da consulta: %d\n", ob.num);
                printf("Id do medico: %d, id do paciente: %d\n", ob.id_medico, ob.id_paciente);
                printf("Data: %02d/%02d/%04d\n", ob.dia, ob.mes, ob.ano);
                printf("Horario de inicio: %02d:%02d\n", ob.ini_hora, ob.ini_min);
                printf("Duracao: %d minutos\n", ob.duracao);
                achou ++;
            }else if(acao == 'a' && ob.num == id_modificar){
                printf("\n------------------\n");
                printf("Id da consulta: %d\n", ob.num);
                printf("Id do medico: %d, id do paciente: %d\n", ob.id_medico, ob.id_paciente);
                printf("Data: %02d/%02d/%04d\n", ob.dia, ob.mes, ob.ano);
                printf("Horario de inicio: %02d:%02d\n", ob.ini_hora, ob.ini_min);
                printf("Duracao: %d minutos\n", ob.duracao);
                achou ++;

                int novo_id_medico;
                int novo_id_paciente;
                printf("Digite o novo id do medico (atual: %d):\n", ob.id_medico);
                if(!Entrada_limpezaBuffer(&novo_id_medico, 'i') ||
                   !IdExiste('m', novo_id_medico)){
                    printf("ID do medico invalido ou nao encontrado.\n");
                    erro++;
                    break;
                }
                printf("Digite o novo id do paciente (atual: %d):\n", ob.id_paciente);
                if(!Entrada_limpezaBuffer(&novo_id_paciente, 'i') ||
                   !IdExiste('p', novo_id_paciente)){
                    printf("ID do paciente invalido ou nao encontrado.\n");
                    erro++;
                    break;
                }
                ob.id_medico = novo_id_medico;
                ob.id_paciente = novo_id_paciente;

                printf("Digite a nova data da consulta - Exemplo: (ano mes dia)\n");
                int data[3];
                if(!Entrada_multiplosInteiros(data, 3)){
                    printf("Entrada invalida. Digite ano mes dia separados por espacos.\n");
                    erro++;
                    break;
                }
                ob.ano = data[0];
                ob.mes = data[1];
                ob.dia = data[2];

                printf("Digite o novo horario da consulta - Exemplo: (horas minutos)\n");
                int horario[2];
                if(!Entrada_multiplosInteiros(horario, 2)){
                    printf("Entrada invalida. Digite horas e minutos separados por espacos.\n");
                    erro++;
                    break;
                }
                ob.ini_hora = horario[0];
                ob.ini_min = horario[1];

                printf("Digite a nova duracao da consulta:\n");
                if(!Entrada_limpezaBuffer(&ob.duracao, 'i')){
                    printf("Entrada invalida para a duracao.\n");
                    erro++;
                    break;
                }
            }
            if(!(acao == 'e' && ob.num == id_modificar)){
                if(!GravarConsulta(arq_temp, &ob)){
                    erro ++;
                }
            }
            if(erro){
                break;
            }
        }
        fclose(arq_orig);
        fclose(arq_temp);

        if(erro){
            printf("Erro ao gravar. Nada foi alterado\n");
            remove("intermediario.dat");
            return 0;
        }
        if(achou == 0){
            printf("Id %d nao foi encontrado\n", id_modificar);
            remove("intermediario.dat");
            return 0;
        }
        /*Criando um backpuk para evitar que o arquivo original seja excluido por erro*/
        if(rename("consulta.dat", "consulta.bak") != 0){
            printf("Erro ao criar backup.\n");
            remove("intermediario.dat");
            return 0;
        }
        if(rename("intermediario.dat", "consulta.dat") != 0){
            rename("consulta.bak", "consulta.dat");
            printf("Erro ao substituir arquivo.\n");
            remove("intermediario.dat");
            return 0;
        }
        remove("consulta.bak");

        if(acao == 'e'){
            printf("Exclusao realizada com sucesso!\n");
        }else{
            printf("Alteracao realizada com sucesso!\n");
        }
        break;
    }
    default:
        break;
    }
    return 1;
}

int Pesquisa(char tip){
    int status = 0;
    int id_pesq;

    switch (tip)
    {
    case 'm':{
        /* Pesquisar medico */
        Medico ob;

        printf("Digite o Id que deseja pesquisar: \n");
        Entrada_limpezaBuffer(&id_pesq, 'i');

        FILE *arq = fopen("medicos.dat", "rb");
        if(arq == NULL){
            printf("Não foi possivel abrir o arquivo medicos.dat\n");
            return 0;
        }
        while(LerMedico(arq, &ob)){
            if(ob.id == id_pesq){
                printf("\n------------------\n");
                printf("Id: %d\n", ob.id);
                printf("Nome: %s\n", ob.nome);
                printf("Especialidade: %s\n", ob.espec);
                status ++;
            }
            free(ob.nome);
            free(ob.espec);
        }
        if(!status){
            printf("ID não encontrado no banco de medicos!\n");
        }

        fclose(arq);
        break;
    }case 'p':{
        /* pesquisar paciente */
        Paciente ob;

        printf("Digite o Id que deseja pesquisar: \n");
        Entrada_limpezaBuffer(&id_pesq, 'i');

        FILE *arq = fopen("paciente.dat", "rb");
        if(arq == NULL){
            printf("Não foi possivel abrir o arquivo paciente.dat");
            return 0;
        }
        while(LerPaciente(arq, &ob)){
            if(ob.id == id_pesq){
                printf("\n------------------\n");
                printf("Id: %d\n", ob.id);
                printf("Nome: %s\n", ob.nome);
                printf("Identidade: %s\n", ob.identidade);
                printf("Endereco: %s\n", ob.end);
                printf("Sexo: %s\n", ob.sexo);
                printf("Telefone: %s\n", ob.telef);
                status ++;
            }
            free(ob.nome);
            free(ob.identidade);
            free(ob.end);
            free(ob.sexo);
            free(ob.telef);
        }
        if(!status){
            printf("ID não encontrado no banco de pacientes!\n");
        }
        fclose(arq);
        break;
    }case 'c':{
        /* pesquisar consulta */
        Consulta ob;

        FILE *arq = fopen("consulta.dat", "rb");
        if(arq == NULL){
            printf("Não foi possivel abrir o arquivo consulta.dat");
            return 0;
        }
        while(LerConsulta(arq, &ob)){
            if(ob.num == id_pesq){
                printf("\n------------------\n");
                printf("Id da consulta: %d\n", ob.num);
                printf("Id do medico: %d, id do paciente: %d\n", ob.id_medico, ob.id_paciente);
                printf("Data: %02d/%02d/%04d\n", ob.dia, ob.mes, ob.ano);
                printf("Horario de inicio: %02d:%02d\n", ob.ini_hora, ob.ini_min);
                printf("Duracao: %d minutos\n", ob.duracao);
                status ++;
            }
        }
        if(!status){
            printf("ID não encontrado no banco de consultas!\n");
        }
        fclose(arq);
        break;
    }
    default:
        break;
    }
    return 1;
}

int Consultas_paciente(int id_paciente){
    /* Achando as consultas do paciente */
    Consulta ob;
    FILE *arq = fopen("consulta.dat", "rb");
    if(arq == NULL){
        printf("Não foi possivel abrir o arquivo consulta.dat\n");
        return 0;
    }
    while(LerConsulta(arq, &ob)){
        if(ob.id_paciente == id_paciente){
            printf("\n------------------\n");
            printf("id da consulta: %d\n", ob.num);
            printf("Id do medico: %d, id do paciente: %d\n", ob.id_medico, ob.id_paciente);
            printf("Data: %02d/%02d/%04d\n", ob.dia, ob.mes, ob.ano);
            printf("Horario de inicio: %02d:%02d\n", ob.ini_hora, ob.ini_min);
            printf("Duracao: %d minutos\n", ob.duracao);
        }
    }
    fclose(arq);
    return 1;
}

int Consultas_medico(int id_medico){
    /* Achando as consultas do medico */
    Consulta ob;
    FILE *arq = fopen("consulta.dat", "rb");
    if(arq == NULL){
        printf("Não foi possivel abrir o arquivo consulta.dat\n");
        return 0;
    }
    while(LerConsulta(arq, &ob)){
        if(ob.id_medico == id_medico){
            printf("\n------------------\n");
            printf("id da consulta: %d\n", ob.num);
            printf("Id do medico: %d, id do paciente: %d\n", ob.id_medico, ob.id_paciente);
            printf("Data: %02d/%02d/%04d\n", ob.dia, ob.mes, ob.ano);
            printf("Horario de inicio: %02d:%02d\n", ob.ini_hora, ob.ini_min);
            printf("Duracao: %d minutos\n", ob.duracao);
        }
    }
    fclose(arq);
    return 1;
}

int Listar_especialidades(char ***especialidades){
    Medico ob;
    int achou = 0;
    int qtd_especialidades = 0;

    FILE *arq_med = fopen("medicos.dat", "rb");
    if(arq_med == NULL){
        printf("Nao foi possivel abrir o arquivo medicos.dat\n");
        *especialidades = NULL;
        return 0;
    }
    *especialidades = NULL;

    while (LerMedico(arq_med, &ob)){
        /* Criando uma lista dinamica com as especialidades cadastradas */
        achou = 0;
        for(int i = 0; i < qtd_especialidades; i++){
            if(strcmp((*especialidades)[i], ob.espec) == 0){
                achou = 1;
                break;
            }
        }
        if(!achou){
            char **temp = (char **)realloc(*especialidades, (qtd_especialidades + 1) * sizeof(char *));
            if(temp == NULL){
                free(ob.nome);
                free(ob.espec);
                break;
            }
            *especialidades = temp;
            (*especialidades)[qtd_especialidades] = strdup(ob.espec);
            if((*especialidades)[qtd_especialidades] == NULL){
                free(ob.nome);
                free(ob.espec);
                break;
            }
            qtd_especialidades++;
        }
        free(ob.nome);
        free(ob.espec);
    }
    /* Imprimindo as especialidades */
    printf("\nEspecialidades cadastradas:\n");
    for(int i = 0; i < qtd_especialidades; i++){
        printf("%d - %s\n", i + 1, (*especialidades)[i]);
    }
    if(qtd_especialidades == 0){
        printf("Nenhuma especialidade cadastrada.\n");
    }
    fclose(arq_med);
    return qtd_especialidades;
}

int Id_medico_PorEspecialidade(int **id_medicos, char *especialidade){
    Medico ob;
    int qtd_id = 0;
    *id_medicos = NULL;

    FILE *arq_med = fopen("medicos.dat", "rb");
    if(arq_med == NULL){
        printf("Não foi possivel abrir o arquivo medicos.dat\n");
        return 0;
    }
    while (LerMedico(arq_med, &ob)){
        if(strcmp(ob.espec, especialidade) == 0){
            int *temp = (int *)realloc(*id_medicos, (qtd_id + 1) * sizeof(int));
            if(temp == NULL){
                free(ob.nome);
                free(ob.espec);
                break;
            }
            *id_medicos = temp;
            (*id_medicos)[qtd_id] = ob.id;
            qtd_id++;
        }
        free(ob.nome);
        free(ob.espec);
    }
    fclose(arq_med);
    return qtd_id;
}

int Pacientes_especialidade(){
    /* Achando os pacientes de uma especialidade */
    Consulta ob_cons;
    Paciente ob_pacie;

    char **especialidades = NULL;
    int qtd_especialidade = Listar_especialidades(&especialidades);
    if(qtd_especialidade == 0){
        return 0;
    }
    printf("Digite o indice da especialidade que deseja listar os pacientes: ");
    int indice_espec;
    if(!Entrada_limpezaBuffer(&indice_espec, 'i') || indice_espec < 1 || indice_espec > qtd_especialidade){
        printf("Indice invalido.\n");
        for(int i = 0; i < qtd_especialidade; i++) free(especialidades[i]);
        free(especialidades);
        return 0;
    }
    char *especialidade = especialidades[indice_espec - 1];

    int *lista_id_espec = NULL;
    int qtd_id = Id_medico_PorEspecialidade(&lista_id_espec, especialidade);
    if(qtd_id == 0){
        for(int i = 0; i < qtd_especialidade; i++) free(especialidades[i]);
        free(especialidades);
        return 0;
    }

    FILE *arq_cons = fopen("consulta.dat", "rb");
    FILE *arq_pacie = fopen("paciente.dat", "rb");

    if(arq_cons == NULL || arq_pacie == NULL){
        printf("Não foi possivel abrir um dos arquivos\n");
        free(lista_id_espec);
        for(int i = 0; i < qtd_especialidade; i++) free(especialidades[i]);
        free(especialidades);
        if(arq_cons != NULL) fclose(arq_cons);
        if(arq_pacie != NULL) fclose(arq_pacie);
        return 0;
    }

    while (LerConsulta(arq_cons, &ob_cons)){
        for(int i = 0; i < qtd_id; i++){
            if(ob_cons.id_medico == lista_id_espec[i]){
                rewind(arq_pacie);
                while (LerPaciente(arq_pacie, &ob_pacie)){
                    if(ob_pacie.id == ob_cons.id_paciente){
                        printf("\n------------------\n");
                        printf("Id: %d\n", ob_pacie.id);
                        printf("Nome: %s\n", ob_pacie.nome);
                        printf("Identidade: %s\n", ob_pacie.identidade);
                        printf("Endereco: %s\n", ob_pacie.end);
                        printf("Sexo: %s\n", ob_pacie.sexo);
                        printf("Telefone: %s\n", ob_pacie.telef);
                    }
                    free(ob_pacie.nome);
                    free(ob_pacie.identidade);
                    free(ob_pacie.end);
                    free(ob_pacie.sexo);
                    free(ob_pacie.telef);
                }
            }
        }
    }
    fclose(arq_cons);
    fclose(arq_pacie);
    free(lista_id_espec);
    for(int i = 0; i < qtd_especialidade; i++){
        free(especialidades[i]);
    }
    free(especialidades);
    return 1;
}