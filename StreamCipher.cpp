#include <iostream>
#include <string>
#include <random>
#include <vector>
#include <limits>

using namespace std;

// Base Abstract Class
class Cipher
{
protected:
    string text;
    string result;
    int key;

public:

    void inputtext(string message)
    {
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "\n Enter the " << message << ": ";
        getline(cin, text);
    }

    void inputkey()
    {
        cout << "\n Enter the value of seed key: ";
        cin >> key;
    }

    virtual void encrypt(int rngChoice) = 0;
    virtual void decrypt(int rngChoice) = 0;

    void display(string operation)
    {
        cout << "\n Input string is : " << text;
        cout << "\n " << operation << " : " << result << endl;
    }
};


// Derived Class for Modulo 26 Stream Cipher
class StreamCipherMod26 : public Cipher
{
private:

    vector<int> keystream;

    // Generates a keystream according to selected RNG
    vector<int> generate_keystream(int rngChoice)
    {
        vector<int> temp(text.length());

        if (rngChoice == 1) // TRNG
        {
            random_device rd;

            for (size_t i = 0; i < text.length(); ++i)
            {
                temp[i] = rd() % 26;
            }
        }

        else if (rngChoice == 2) // PRNG
        {
            mt19937 gen(key);
            uniform_int_distribution<int> dist(0, 25);

            for (size_t i = 0; i < text.length(); ++i)
            {
                temp[i] = dist(gen);
            }
        }

        else if (rngChoice == 3) // Demonstration PRNG (NOT CSPRNG)
        {
            seed_seq seq{
                static_cast<unsigned int>(key),
                static_cast<unsigned int>(key ^ 12345),
                static_cast<unsigned int>(key + 54321),
                static_cast<unsigned int>(key * 17)
            };

            mt19937_64 gen(seq);
            uniform_int_distribution<int> dist(0, 25);

            for (size_t i = 0; i < text.length(); ++i)
            {
                temp[i] = dist(gen);
            }
        }

        return temp;
    }


    // Display generated keystream
    void display_keystream()
    {
        cout << "\n Generated Keystream : ";

        for (size_t i = 0; i < keystream.size(); i++)
        {
            cout << keystream[i];

            if (i != keystream.size() - 1)
                cout << " ";
        }

        cout << endl;
    }


    void display_rng(int rngChoice)
    {
        cout << "\n RNG Selected : ";

        if (rngChoice == 1)
            cout << "TRNG";

        else if (rngChoice == 2)
            cout << "PRNG";

        else if (rngChoice == 3)
            cout << "Demonstration PRNG (NOT CSPRNG)";

        cout << endl;
    }


public:

    // Encryption: (Text + Keystream) mod 26
    void encrypt(int rngChoice) override
    {
        result = "";

        display_rng(rngChoice);

        cout << "\n Plain Text : " << text << endl;

        if (rngChoice == 2 || rngChoice == 3)
        {
            cout << " Seed Key : " << key << endl;
        }

        keystream = generate_keystream(rngChoice);

        display_keystream();

        for (size_t i = 0; i < text.length(); i++)
        {
            int shift = keystream[i];

            if (text[i] >= 'a' && text[i] <= 'z')
            {
                result += char((text[i] - 'a' + shift) % 26 + 'a');
            }

            else if (text[i] >= 'A' && text[i] <= 'Z')
            {
                result += char((text[i] - 'A' + shift) % 26 + 'A');
            }

            else
            {
                result += text[i];
            }
        }

        cout << "\n Encrypted Text : " << result << endl;
    }


    // Decryption: (Text - Keystream + 26) mod 26
    void decrypt(int rngChoice) override
    {
        result = "";

        display_rng(rngChoice);

        cout << "\n Cipher Text : " << text << endl;

        if (rngChoice == 2 || rngChoice == 3)
        {
            cout << " Seed Key : " << key << endl;

            // Same seed generates the same keystream
            keystream = generate_keystream(rngChoice);
        }

        else if (rngChoice == 1)
        {
            // For TRNG use the keystream generated during encryption
            if (keystream.size() != text.length())
            {
                cout << "\n TRNG Keystream is not available!";
                cout << "\n Decryption cannot be performed.\n";
                return;
            }
        }

        display_keystream();

        for (size_t i = 0; i < text.length(); i++)
        {
            int shift = keystream[i];

            if (text[i] >= 'a' && text[i] <= 'z')
            {
                result += char((text[i] - 'a' - shift + 26) % 26 + 'a');
            }

            else if (text[i] >= 'A' && text[i] <= 'Z')
            {
                result += char((text[i] - 'A' - shift + 26) % 26 + 'A');
            }

            else
            {
                result += text[i];
            }
        }

        cout << "\n Decrypted Text : " << result << endl;
    }
};


int main()
{
    StreamCipherMod26 cipher;

    int primaryChoice, rngChoice;

    do
    {
        cout << "\n\n ================================";
        cout << "\n ===== Stream Cipher Menu ======";
        cout << "\n ================================";

        cout << "\n 1. Encryption";
        cout << "\n 2. Decryption";
        cout << "\n 3. Exit";

        cout << "\n Enter your choice: ";
        cin >> primaryChoice;


        if (primaryChoice == 1 || primaryChoice == 2)
        {
            cout << "\n --- Select Random Number Generator (RNG) ---";

            cout << "\n 1. TRNG   (True Random Number Generator)";
            cout << "\n 2. PRNG   (Pseudo Random Number Generator)";
            cout << "\n 3. Demonstration PRNG (NOT CSPRNG)";

            cout << "\n Choose RNG type: ";
            cin >> rngChoice;


            if (rngChoice < 1 || rngChoice > 3)
            {
                cout << "\n Invalid RNG Choice!";
                continue;
            }


            if (primaryChoice == 1)
            {
                cipher.inputtext("Plain Text");

                if (rngChoice == 2 || rngChoice == 3)
                {
                    cipher.inputkey();
                }

                cout << "\n -------- ENCRYPTION DETAILS --------";

                cipher.encrypt(rngChoice);
            }


            else if (primaryChoice == 2)
            {
                cipher.inputtext("Cipher Text");

                if (rngChoice == 2 || rngChoice == 3)
                {
                    cipher.inputkey();
                }

                cout << "\n -------- DECRYPTION DETAILS --------";

                cipher.decrypt(rngChoice);
            }
        }


        else if (primaryChoice == 3)
        {
            cout << "\n Exiting Program...\n";
        }


        else
        {
            cout << "\n Invalid Choice! Please enter a valid option.\n";
        }

    } while (primaryChoice != 3);


    return 0;
}
