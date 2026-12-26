#include "crow.h"
#include <sqlite3.h>
#include <unordered_map>
#include <string>
#include <iostream>
#include <ctime>
#include "CTF_Server.h"

//This file handles main server start/stop

extern void setup_register_route(crow::SimpleApp& app, sqlite3* DB_connection, std::unordered_map<std::string, std::time_t>& ip_table);
extern void setup_password_update_route(crow::SimpleApp& app, sqlite3* DB_write_connection,  sqlite3* DB_read_connection, std::unordered_map<std::string, std::time_t>& ip_table);
extern void setup_team_delete_route(crow::SimpleApp& app, sqlite3* DB_write_connection,  sqlite3* DB_read_connection, std::unordered_map<std::string, std::time_t>& ip_table);
extern void setup_team_details_route(crow::SimpleApp& app, sqlite3* DB_write_connection,  sqlite3* DB_read_connection, std::unordered_map<std::string, std::time_t>& ip_table);
extern void setup_team_details_delete_route(crow::SimpleApp& app, sqlite3* DB_write_connection, sqlite3* DB_read_connection, std::unordered_map<std::string, std::time_t>& ip_table);
extern sqlite3* loadDB_write(char dbname[]);
extern sqlite3* loadDB_read(char dbname[]);
extern int setup_db(sqlite3* DB_connection);
std::unordered_map<std::string, std::time_t> ip_table(EXPECTED_CLIENTS);
//Doing this to prevent having to lock ip_table for read & insertions at the same time causing undefined behaviours.

int main(){
    crow::SimpleApp app;
    sqlite3* db_write_connection=loadDB_write(DBNAME);
    sqlite3* db_read_connection=loadDB_read(DBNAME);
    setup_db(db_write_connection);
    //Register port.
    printf("\n");
    setup_register_route(app, db_write_connection, ip_table);     // Use <ip>:8000/register
    setup_password_update_route(app, db_write_connection, db_read_connection, ip_table);		// Use <ip>:8000/register
    setup_team_delete_route(app, db_write_connection, db_read_connection, ip_table);		// Use <ip>:8000/register
    setup_team_details_route(app, db_write_connection, db_read_connection, ip_table);     // Use <ip>:8000/team/member/<int:0/1/2/3>
    setup_team_details_delete_route(app, db_write_connection, db_read_connection, ip_table);     // Use <ip>:8000/team/member/<int:0/1/2/3>
    app.port(8000).multithreaded().run();
}
