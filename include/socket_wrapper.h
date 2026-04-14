#ifndef SOCKET_WRAPPER_H
#define SOCKET_WRAPPER_H
#ifdef _WIN32
	#include<winsock2.h>	
	#include<ws2tcpip.h>
	#pragma comment(lib,"ws2_32.lib)
#else
	#include<sys/socket.h>
	#include<netinet/in.h>
	#include<arpa/inet.h>
	#include<unistd.h>
	#include<fcntl.h>
	#include<errno.h>
	#include<netdb.h>
#ifdef _WIN32
	using socklen_t =int
#else
	#define SOCKET int
	#define INVALID_SOCKET(-1)
	#define SOCKET_ERROR(-1)
	#define closesocket close
#include<iostream>
#include<string>
#include<cstring>
#include<vector>
#include<thread>
#include<mutex>
#include<algorithm>
#endif

