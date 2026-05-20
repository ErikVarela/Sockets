#include <stdio.h>
#include <winsock2.h>

int main()
{
    WSADATA wsa;
    SOCKET s;
    struct sockaddr_in servidor;
    char mensagem[100];
    char resposta_servidor[2000];

    WSAStartup(MAKEWORD(2,2), &wsa);
    s = socket(AF_INET, SOCK_STREAM, 0);

    servidor.sin_addr.s_addr    = inet_addr("127.0.0.1");
    servidor.sin_family         =  AF_INET;
    servidor.sin_port           = htons(8080);

    if (connect(s,(struct sockaddr *)&servidor, sizeof(servidor))>0)
    {
        printf("Erro ao conectar!\n");
        return 1;
    }

    printf("Digite sua mensagem para o servidor : ");
    fgets(mensagem, 100, stdin);

    send(s, mensagem, strlen(mensagem),0);

    int tam = recv(s, resposta_servidor,2000,0);
    if (tam > 0)
    {
        resposta_servidor[tam] = '\0';
        printf("Resposta do Servidor: %s\n", resposta_servidor);
    }
    closesocket(s);
    WSACleanup();
    return 0;

}
