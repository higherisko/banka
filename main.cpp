#include <iostream>
#include <string>
#include <vector>

class account {
    private:
        class session {
            public:
                std::string address;
                int tries = 5;
                bool connected = false;
                session(std::string newAddress) {
                    address = newAddress;
                }
        };

        std::vector<session> sessions;
        float cash = 0;
        int pass;
        std::string name = "";
    public:
        account(std::string newName,int newPass) {
            name = newName;
            pass = newPass;
        }

        std::string getName() {
            return name;
        }

        int login(std::string tryAddress,int tryPass) {
            for (int i = 0; i<sessions.size(); i++) {
                if (sessions.at(i).address == tryAddress) {
                    if (sessions.at(i).tries <= 0) {
                        return 1;
                    }
                    if (tryPass == pass) {
                        sessions.at(i).connected = true;
                        return 0;
                    } else {
                        sessions.at(i).tries--;
                        return 2;
                    }
                }
            }
            sessions.push_back(session(tryAddress));
            return login(tryAddress,tryPass);
        }

        void logout(std::string tryAddress) {
            for (int i = 0; i<sessions.size(); i++) {
                if (sessions.at(i).address == tryAddress && sessions.at(i).connected) {
                    sessions.at(i).connected = false;
                    return;
                }
            }
        }

        bool askIfLog(std::string address) {
            for (int i = 0; i<sessions.size(); i++) {
                if (sessions[i].address == address && sessions[i].connected) {
                    return true;
                } else {
                    return false;
                }
            }
            return false;
        }
};

std::vector<account> accounts;
std::string input;
int connectedTo = -1;

int main() {
    accounts.push_back(account("test",213));
    while (true) {
        if (connectedTo < 0) {
            std::cout << "\nLogged out >";
            std::cin >> input;
            if (input == "login") {
                std::string inName;
                int inPass;
                std::cout << "account name: ";
                std::cin >> inName;
                std::cout << "password: ";
                std::cin >> inPass;
                for (int i = 0; i<accounts.size(); i++) {
                    if (accounts[i].getName() == inName) {
                        switch(accounts[i].login("test",inPass)) {
                            case 1:
                                std::cout << "ERROR 1: Try again later";
                                break;
                            case 2:
                                std::cout << "ERROR 2: Wrong password";
                                break;
                            case 0:
                                std::cout << "SUCCESS: Valid information";
                                connectedTo = i;
                                break;
                            default:
                                std::cout << "UNKNOWN";
                                break;
                        }
                        break;
                    }
                }
            }
        } else {
            if (!accounts[connectedTo].askIfLog("test")) {
                connectedTo = -1;
                continue;
            }
            std::cout << "\nLogged into " + accounts[connectedTo].getName() + " >";
            std::cin >> input;
            if (input == "logout") {
                accounts[connectedTo].logout("test");
            }
        }
    }

    return 1;
}