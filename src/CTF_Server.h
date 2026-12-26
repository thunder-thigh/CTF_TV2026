//This file handles definitions and compiler macros
#define EXPECTED_CLIENTS 100
//#define RATE_LIMIT_INTERVAL 1		//int32 seconds, default is 1 seconds, -1 to disable rate limiting
#ifndef IPRATE
	#define IPRATE 1
#endif
#ifndef DBNAME
	#define DBNAME "users.db"
#endif
