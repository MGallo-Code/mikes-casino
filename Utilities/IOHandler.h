//
// Created by moses on 2/26/2023.
//

#ifndef M2OEP_MAGALLO_IOHANDLER_H
#define M2OEP_MAGALLO_IOHANDLER_H

#import <map>
#import <string>
using namespace std;

static const string USERS_FILE_PATH = "../user_dat.txt";

class IOHandler {
public:
    /* Loads a list of users and their winnings into map
     * Returns: map filled with users loaded from file
     */
    static map<string, int> load_users();

    /* Saves map of users to file
     * users: Map with key (username) and value (winnings)
     */
    static void save_users(map<string, int>& users);
};


#endif //M2OEP_MAGALLO_IOHANDLER_H
