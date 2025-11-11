/* The purpose of this program is to demonstrate how password security works using
 * hashing, salting, and peppering. Each user in the system has a unique userName a salt
 * meaning a random short string added to the password. Therefore we have a hashed password
 * created by combining the user password + salt + a secret pepper.
 *
 * When the user logs in, the program re creates the hash from their input password,
 * using the stored salt and the same pepper. If the new hash matches the stored one,
 * access is granted if not is denied.
 *
 * This process mimics how websites store passwords safely without ever having to save the real one
 * themselves.
 */

#include <iostream> // used for inputs and outputs
#include <string> // used for STD::string type
#include <unordered_map> // used for string users in a key value structured
#include <functional> // used for STD::hash
#include <utility> // used for SDT::pair


// Hash_password , combine salt + pepper + password = resulting in a unique numerical value
static std::size_t hash_password(const std::string& password,
    const std::string& salt, const std::string& pepper)
    {
    std::hash<std::string> hashed; // turns the string into a big number
    return hashed(salt + password + pepper); // join them together (salt + password + pepper)
    }

//////////////////

// the main program
int main ()
    {
    // the pepper acts as a hidden server that isnt stored with the data.
    const std::string PEPPER = "ThisIsMySecretPepper";

    // user database stores key=username, value=pair of hashed password and salt.
    std::unordered_map<std::string, std::pair<std::size_t, std::string>> users;

    //Existing predefined users with precomputed hashes
    users["alice"] = {13501397344468332370ULL, "0zu1"}; // password = Pa$$w0rd
    users["joe"]   = {3267228460574923734ULL,  "ta9d"}; // password = s3cr3t!
    users["bob"]   = {2344051515977218450ULL,  "j67u"}; // password = hunter2

    // adding 3 new user, each user entry generates a hash using the function above
    // we pass the chosen password a unique salt and papper
    users["esteban"] = { hash_password("Duca@123", "x1a2", PEPPER), "x1a2" };
    users["melanie"] = { hash_password("STEMrocks!", "t7p9", PEPPER), "t7p9" };
    users["vision"]  = { hash_password("ARvizor2025", "z8y3", PEPPER), "z8y3" };

    // login process
    std::cout << "User name: "; std::string user; std::cin>>user; // user to type their username

    // look up the users name in unordered_map
    auto it=users.find(user);
    if (it==users.end())
        {
        std::cout << "User not found.\n";
        return 1; // if user is not found return 1 print the message and end program
        }

    // ask the user for the password
    std::cout<<"Enter password: ";
    std::string password;
    std::cin >> password;

    // Recalculate the hash using the entered password,
    std::size_t test = hash_password(password, it->second.second, PEPPER);

    // compare the recalculated hash to the stored hash
    if (test == it->second.first)
        std::cout<<"Access granted: ";
    else
        std::cout<<"Access denied: ";

    }





























