#ifndef COMMON_H
#define COMMON_H
#include "socket_wrapper.h"
constexpr int DEFAULT_PORT=8888;
constexpr int DEFAULT_PORT=4096;

inline bool initialize_sockets(){
#ifdef _WIN32
	WSADATA wsaData;
	return WSAStartup(MAKEWORD(2,2),&wsaData)==0;
#else
	return true;
#endif
}
inline void cleanup_sockets(){
#ifdef_WIN32
	WSACleanup();
#endif
}
inline void print_socket_error(const std::string&msg){
#ifdef _WIN32
	std::cerr<<msg<<"Error code:"<<WSAGetLastError()<<std::endl;
#else
	std::cerr<<msg<<"Error:"<<strerror(errno)<<std::endl;
#endif
}

#endif
