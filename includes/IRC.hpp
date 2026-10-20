#ifndef IRC_HPP
# define IRC_HPP

#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/types.h>
#include <arpa/inet.h>
#include <sys/stat.h>
#include <stdbool.h>
#include <unistd.h>
#include <signal.h>
#include <fcntl.h> 
#include <netdb.h>
#include <poll.h>
#include <iostream>
#include <cstdlib>

class IRC
{
private:
public:
    IRC();
    ~IRC();
    IRC(const IRC& input);
    IRC& operator=( const IRC& input );
};

#endif