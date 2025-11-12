#include<iostream>
#include<unistd.h>
#include<arpa/inet.h>
#include<cstring>
#include<thread>
using namespace std;

#define BUFFER 1024
#define PORT 5000

int main()
{
    int client_socket;
    sockaddr_in server_addr;
    char buffer[BUFFER];
    
    client_socket = socket(AF_INET,SOCK_STREAM,0);
    if(client_socket == -1)
    {
        cout<<"socket creation failed"<<endl;
        return -1;
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = inet_addr("127.0.0.1");
    
    if(connect(client_socket,(sockaddr*)&server_addr,sizeof(server_addr)) == -1)
    {
        cout<<"connection failed"<<endl;
        return -1;
    }
    
    cout<<"connected "<<endl;
    while(true)
    {
        string message;
        cout<<"You ";
        getline(cin,message);
        send(client_socket,message.c_str(),message.size(),0);
        memset(buffer,0,BUFFER);
        int bytes_recieved = recv(client_socket,buffer,BUFFER,0);
        if(bytes_recieved > 0)
        {
            cout<<"response "<<buffer<<endl;
        }
    }
    close(client_socket);
    return 0;
}