#include <stdio.h>
#include <winsock2.h>
int main()
{
    WSADATA wsa;
    SOCKET  s, novo_socket;
    struct  sockaddr_in servidor, cliente;
    int     c;
    char    buffer[2000];
    char    *resposta = "Servidor; Mensagem recebidacom sucesso! \n";

    WSAStartup(MAKEWORD(2,2), &wsa);
    s                           = socket(AF_INET, SOCK_STREAM, 0);

    servidor.sin_family         = AF_INET;
    servidor.sin_addr.s_addr    = INADDR_ANY;
    servidor.sin_port           = htons(8080);

    bind(s,(struct sockaddr *)&servidor, sizeof(servidor));
    listen(s,3);

    printf("Servidor Windows aguardando na porta 8080...\n");
    c               = sizeof(struct sockaddr_in);
    novo_socket     = accept(s,(struct sockaddr *)&cliente, &c);

    int tamanho     = recv(novo_socket, buffer, 2000, 0);
    if(tamanho > 0){
        buffer[tamanho] = '\0';
        printf("Mensagem do cliente: %s\n", buffer);
    }
    send(novo_socket, resposta, strlen(resposta),0);

    closesocket(novo_socket);
    closesocket(c);
    WSACleanup();
    return 0;
}
