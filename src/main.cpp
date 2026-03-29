#include <bits/stdc++.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <unistd.h>
using namespace std;

int main(){
    int server_fd = socket(AF_INET, SOCK_STREAM, 0); //Create Socket-(server door)
    if(server_fd < 0){
        cerr<<"Socket Creation Failed"<<endl;
        return 1;
    }
// Define the address structure for the server
    struct sockaddr_in address; 
    address.sin_family = AF_INET; // for IPv4
    address.sin_addr.s_addr = INADDR_ANY; // Accept from any IP address
    address.sin_port = htons(8080); // Convert port to network byte order

    if(bind(server_fd, (struct sockaddr*)&address, sizeof(address))<0){
        cerr<<"Bind failed!"<<endl; // Attach socket to port 8080
        return 1;
    }
    if(listen(server_fd, 10)<0){  // Ready to accept up to 10 pending connections
        cerr<<"Listen failed!"<<endl;
        return 1;
    }
    cout<<"Server is listening on port 8080..."<<endl;

    while(true){
        int client_socket = accept(server_fd, NULL, NULL); //new socket for each client connection
        if(client_socket<0){
            cerr<<"Accept failed!"<<endl;
            continue;
        }

        char buffer[2048] = {0}; // Reads raw HTTP request into buffer
        read(client_socket, buffer, sizeof(buffer)); 
        cout<<"Received Request ->"<<buffer<<endl;

        string response = "HTTP/1.1 200 OK\r\n Content-Type: text/plain\r\n Content-Length: 29\r\n\r\n
                Hello from the API Gateway!!!" ;
/*HTTP/1.1 200 OK
Content-Type: text/plain
Content-Length: 29
Hello from the API Gateway!!!
*/
        write(client_socket, response.c_str(), response.length());

        close(client_socket);
    }
    
close(server_fd);
return 0;
}