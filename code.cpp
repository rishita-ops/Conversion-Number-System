#include<bits/stdc++.h>
using namespace std;
int main()
{
    int choice;
    cout<<"Menu:\n";
    cout<<"1. Decimal to Binary\n";
    cout<<"2. Decimal to Octal\n";
    cout<<"3. Decimal to Hexadecimal\n";
    cout<<"4. Binary to Decimal\n";
    cout<<"5. Binary to Octal\n";
    cout<<"6. Binary to Hexadecimal\n";
    cout<<"7. Octal to Decimal\n";
    cout<<"8. Octal to Binary\n";
    cout<<"9. Octal to Hexadecimal\n";
    cout<<"10. Hexadecimal to Decimal\n";
    cout<<"11. Hexadecimal to Binary\n";
    cout<<"12. Hexadecimal to Octal\n";
    cout<<"Enter your choice: ";
    cin>>choice;
    switch(choice)
    {
        case 1:
            {
                int n;
                cout<<"Enter a decimal number: ";
                cin>>n;
                string binary = "";
                while(n>0)
                {
                    binary = to_string(n%2) + binary;
                    n /= 2;
                }
                cout<<"Binary: "<<binary<<endl;
                break;
            }
        case 2:
            {
                int n;
                cout<<"Enter a decimal number: ";
                cin>>n;
                string octal = "";
                while(n>0)
                {
                    octal = to_string(n%8) + octal;
                    n /= 8;
                }
                cout<<"Octal: "<<octal<<endl;
                break;
            }
        case 3:
            {
                int n;
                cout<<"Enter a decimal number: ";
                cin>>n;
                string hexadecimal = "";
                while(n>0)
                {
                    int rem = n%16;
                    if(rem<10)
                        hexadecimal = to_string(rem) + hexadecimal;
                    else
                        hexadecimal = char(rem-10+'A') + hexadecimal;
                    n /= 16;
                }
                cout<<"Hexadecimal: "<<hexadecimal<<endl;
                break;
            }
        case 4:
            {
                string binary;
                cout<<"Enter a binary number: ";
                cin>>binary;
                int decimal = 0;
                for(int i=0; i<binary.size(); i++)
                    decimal = decimal*2 + (binary[i]-'0');
                cout<<"Decimal: "<<decimal<<endl;
                break;
            }
        case 5:
            {
                string binary;
                cout<<"Enter a binary number: ";
                cin>>binary;
                int decimal = 0;
                for(int i=0; i<binary.size(); i++)
                    decimal = decimal*2 + (binary[i]-'0');
                string octal = "";
                while(decimal>0)                {
                    octal = to_string(decimal%8) + octal;
                    decimal /= 8;
                }
                cout<<"Octal: "<<octal<<endl;
                break;
            }
        case 6:
            {
                string binary;
                cout<<"Enter a binary number: ";
                cin>>binary;
                int decimal = 0;
                for(int i=0; i<binary.size(); i++)
                    decimal = decimal*2 + (binary[i]-'0');
                string hexadecimal = "";
                while(decimal>0)
                {
                    int rem = decimal%16;
                    if(rem<10)
                        hexadecimal = to_string(rem) + hexadecimal;
                    else
                        hexadecimal = char(rem-10+'A') + hexadecimal;
                    decimal /= 16;
                }
                cout<<"Hexadecimal: "<<hexadecimal<<endl;
                break;
            }
        case 7:
            {
                string octal;
                cout<<"Enter an octal number: ";
                cin>>octal;
                int decimal = 0;
                for(int i=0; i<octal.size(); i++)
                    decimal = decimal*8 + (octal[i]-'0');
                cout<<"Decimal: "<<decimal<<endl;
                break;
            }
        case 8:
            {
                string octal;
                cout<<"Enter an octal number: ";
                cin>>octal;
                int decimal = 0;
                for(int i=0; i<octal.size(); i++)
                    decimal = decimal*8 + (octal[i]-'0');
                string binary = "";
                while(decimal>0)
                {
                    binary = to_string(decimal%2) + binary;
                    decimal /= 2;
                }
                cout<<"Binary: "<<binary<<endl;
                break;
            }
        case 9:
            {
                string octal;
                cout<<"Enter an octal number: ";
                cin>>octal;
                int decimal = 0;
                for(int i=0; i<octal.size(); i++)
                    decimal = decimal*8 + (octal[i]-'0');
                string hexadecimal = "";
                while(decimal>0)
                {
                    int rem = decimal%16;
                    if(rem<10)
                        hexadecimal = to_string(rem) + hexadecimal;
                    else
                        hexadecimal = char(rem-10+'A') + hexadecimal;
                    decimal /= 16;
                }
                cout<<"Hexadecimal: "<<hexadecimal<<endl;
                break;
            }
        case 10:
            {
                string hexadecimal;
                cout<<"Enter a hexadecimal number: ";
                cin>>hexadecimal;
                int decimal = 0;
                for(int i=0; i<hexadecimal.size(); i++)
                {
                    char ch = hexadecimal[i];
                    if(ch>='0' && ch<='9')
                        decimal = decimal*16 + (ch-'0');
                    else if(ch>='A' && ch<='F')
                        decimal = decimal*16 + (ch-'A'+10);
                    else if(ch>='a' && ch<='f')
                        decimal = decimal*16 + (ch-'a'+10);
                }
                cout<<"Decimal: "<<decimal<<endl;
                break;
            }
        case 11:
            {
                string hexadecimal;
                cout<<"Enter a hexadecimal number: ";
                cin>>hexadecimal;
                int decimal = 0;
                for(int i=0; i<hexadecimal.size(); i++)
                {
                    char ch = hexadecimal[i];
                    if(ch>='0' && ch<='9')
                        decimal = decimal*16 + (ch-'0');
                    else if(ch>='A' && ch<='F')
                        decimal = decimal*16 + (ch-'A'+10);
                    else if(ch>='a' && ch<='f')
                        decimal = decimal*16 + (ch-'a'+10);
                }
                string binary = "";
                while(decimal>0)
                {
                    binary = to_string(decimal%2) + binary;
                    decimal /= 2;
                }
                cout<<"Binary: "<<binary<<endl;
                break;
            }
        case 12:
            {
                string hexadecimal;
                cout<<"Enter a hexadecimal number: ";
                cin>>hexadecimal;
                int decimal = 0;
                for(int i=0; i<hexadecimal.size(); i++)
                {
                    char ch = hexadecimal[i];
                    if(ch>='0' && ch<='9')
                        decimal = decimal*16 + (ch-'0');
                    else if(ch>='A' && ch<='F')
                        decimal = decimal*16 + (ch-'A'+10);
                    else if(ch>='a' && ch<='f')
                        decimal = decimal*16 + (ch-'a'+10);
                }
                string octal = "";
                while(decimal>0)
                {
                    octal = to_string(decimal%8) + octal;
                    decimal /= 8;
                }
                cout<<"Octal: "<<octal<<endl;
                break;
            }
        default:
            cout<<"Invalid choice!"<<endl;
    }
    return 0;
}