#include<iostream>
#include<unistd.h>
#include<arpa/inet.h>
#include<cstring>
#include<thread>
using namespace std;

#define BUFFER 1024
#define PORT 5000

void handle_client(int client_socket,sockaddr_in client_addr)
{
    string client_ip = inet_ntoa(client_addr.sin_addr);
    int client_port = ntohs(client_addr.sin_port);
    char buffer[BUFFER];
    cout<<"connected "<<client_ip<<" : "<<client_port<<endl;
    while(true)
    {
        memset(buffer,0,BUFFER);
        int bytes_recieved = recv(client_socket,buffer,BUFFER,0);
        if(bytes_recieved < 0)
        {
            cout<<"disconnected "<<client_ip<<" : "<<client_port<<endl;
            break;
        }
        cout<<"recieved = "<<buffer<<endl;
        send(client_socket,buffer,bytes_recieved,0);
    }
}

int main()
{
    int server_socket;
    sockaddr_in server_addr;
    
    server_socket = socket(AF_INET,SOCK_STREAM,0);
    if(server_socket == -1)
    {
        cout<<"socket creation failed"<<endl;
        return -1;
    }
    
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(PORT);
    server_addr.sin_addr.s_addr = INADDR_ANY;
    
    if(bind(server_socket,(sockaddr*)&server_addr,sizeof(server_addr)) == -1)
    {
        cout<<"binding failed"<<endl;
        return -1;
    }
    
    if(listen(server_socket,5) == -1)
    {
        cout<<"listening failed "<<endl;
        return -1;
    }
    
    while(true)
    {
        int client_socket;
        sockaddr_in client_addr;
        socklen_t client_size = sizeof(client_addr);
        client_socket = accept(server_socket,(sockaddr*)&client_addr,&client_size);
        if(client_socket == -1)
        {
            cout<<"client failed"<<endl;
            continue;
        }
        thread t(handle_client,client_socket,client_addr);
        t.detach();
    }
    close(server_socket);
    return 0;
}
