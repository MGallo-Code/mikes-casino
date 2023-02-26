//
// Created by moses on 2/26/2023.
//

#include <fstream>
#include <iostream>
#include "IOHandler.h"

map<string, int> IOHandler::load_users() {
    // Open file
    ifstream in_file(USERS_FILE_PATH);

    // Initialize users map
    map<string, int> users;

    // If file isn't open
    if (!in_file.is_open()) {
        cout << "Failed to open input file!" << endl;
        return users;
    }

    string username;
    int winnings;
    // Read user information into map
    while (in_file >> username >> winnings) {
        users[username] = winnings;
    }

    // Close file stream
    in_file.close();
    return users;
}

void IOHandler::save_users(map<string, int>& users) {
    // Open file for writing
    ofstream out_file(USERS_FILE_PATH);

    // If file isn't open return
    if (!out_file.is_open()) {
        cout << "Failed to open output file!" << endl;
        return;
    }
    // Write data
    for (auto user_data : users) {
        out_file << user_data.first << " " << user_data.second << endl;
    }
}
