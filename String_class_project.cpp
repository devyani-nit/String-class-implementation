#include<iostream>
#include<stdio.h>
using namespace std;

class STRING;
void m_strcpy(STRING &, const STRING &);

class STRING
{
        char *s;
        public:
               STRING()                             // Default constructor
               {
                       s = new char[30];
                       s[0]='\0';
               }

               STRING(const char *p)                // parameterized constructor
               {
                       int i;
                       for(i=0;p[i]!='\0';i++);

                       s = new char[i+1];

                       for(i=0;p[i];i++)
                               s[i]=p[i];

                       s[i]='\0';
               }

               STRING(const STRING &t)      // copy constructor
               {
                       s = nullptr;
                       m_strcpy(*this,t);
               }

               ~STRING()                   // destructor
               {
                       delete []s;
               }

               STRING& operator =(const STRING &t)      // (=) operator overloading
               {
                       m_strcpy(*this,t);
                       return *this;
               }

               STRING operator +(STRING &t)      // (+) operator overloading
               {
                       STRING temp(*this);
                       m_strcat(temp,t);
                       return temp;
               }

               char& operator [](int index)      // [] subscript op overloading
               {
                       return s[index];
               }

               void getData()
               {
                       cout << s << endl;
               }

               friend istream& operator >> (istream&,STRING &);
               friend ostream& operator << (ostream&,STRING &);

               friend bool operator >(const STRING &p, const STRING &q);
               friend bool operator <(const STRING &p, const STRING &q);
               friend bool operator >=(const STRING &p, const STRING &q);
               friend bool operator <=(const STRING &p, const STRING &q);
               friend bool operator !=(const STRING &p, const STRING &q);
               friend bool operator ==(const STRING &p, const STRING &q);

               friend void m_strcpy(STRING &d2, const STRING &d1);
               friend void m_strncpy(STRING &d2,const STRING &d1,int n);

               friend int m_strcmp(const STRING &d2,const STRING &d1);
               friend int m_strncmp(const STRING &d2,const STRING &d1,int n);

               friend void m_strcat(STRING &d2,STRING &d1);
               friend void m_strncat(STRING &d2,STRING &d1,int n);

               friend void m_strrev(STRING &d);

               friend void m_strupr(STRING &d);
               friend void m_strlwr(STRING &d);

               friend char* m_strchr(STRING &d, char ch);
               friend char* m_strrchr(STRING &d, char ch);

               friend int m_strstr(STRING &d,const char *p);

               friend int m_strlen(STRING &d);
};

//-------------------------------------------------------

istream& operator >> (istream &in,STRING &t)
{
        //in >> t.s;
        in.getline(t.s,30);
        return cin;
}

ostream& operator << (ostream &out,STRING &t)
{
        out << t.s;
        return cout;
}

//----------------------------------------------------------

bool operator >(const STRING &p, const STRING &q)
{
        return m_strcmp(p,q) > 0;
}
bool operator <(const STRING &p, const STRING &q)
{
        return m_strcmp(p,q) < 0;
}
bool operator >=(const STRING &p, const STRING &q)
{
        return m_strcmp(p,q) >= 0;
}
bool operator <=(const STRING &p, const STRING &q)
{
        return m_strcmp(p,q) <= 0;
}
bool operator !=(const STRING &p, const STRING &q)
{
        return m_strcmp(p,q) != 0;
}
bool operator ==(const STRING &p, const STRING &q)
{
        return m_strcmp(p,q) == 0;
}

//----------------------------------------------------------

//----------------------strcpy----------------------------

void m_strcpy(STRING &d2,const STRING &d1)
{
        int i;
        for(i=0;d1.s[i];i++);

        char *temp = new char[i+1];

        for(i=0;d1.s[i];i++)
                temp[i] = d1.s[i];

        temp[i]='\0';

        delete []d2.s;
        d2.s=temp;
}

//----------------------strncpy----------------------------

void m_strncpy(STRING &d2,const STRING &d1,int n)
{
        if(n<0)
                return;

        char *temp = new char[n+1];
        int i;

        for(i=0;i<n && d1.s[i]!='\0';i++)
                temp[i] = d1.s[i];

        while(i<n)
        {
                temp[i]='\0';
                i++;
        }

        temp[n]='\0';

        delete []d2.s;
        d2.s=temp;
}

//----------------------strcmp----------------------------

int m_strcmp(const STRING &d2,const STRING &d1)
{
        int i;

        for(i=0;d2.s[i] && d1.s[i];i++)
        {
                if(d2.s[i] != d1.s[i])
                        return d2.s[i]-d1.s[i];
        }

        return d2.s[i]-d1.s[i];
}

//----------------------strncmp----------------------------

int m_strncmp(const STRING &d2,const STRING &d1,int n)
{
        int i;

        for(i=0;i<n && d2.s[i] && d1.s[i];i++)
        {
                if(d2.s[i]!=d1.s[i])
                        return d2.s[i]-d1.s[i];
        }

        if(i==n)
                return 0;

        return d2.s[i]-d1.s[i];
}

//----------------------strcat-----------------------------

void m_strcat(STRING &d2,STRING &d1)
{
        int i,j;

        for(i=0;d2.s[i];i++);
        for(j=0;d1.s[j];j++);

        char *temp = new char[i+j+1];

        for(int k=0;k<i;k++)
                temp[k] = d2.s[k];

        for(int k=0;k<j;k++)
                temp[i+k] = d1.s[k];

        temp[i+j] = '\0';

        delete []d2.s;
        d2.s=temp;
}

//------------------------strncat--------------------------

void m_strncat(STRING &d2,STRING &d1,int n)
{
        if(n<0)
                return;

        int i,j;

        for(i=0;d2.s[i];i++);
        for(j=0;d1.s[j] && j<n;j++);

        char *temp = new char[i+j+1];

        for(int k=0;k<i;k++)
                temp[k] = d2.s[k];

        for(int k=0;k<j;k++)
                temp[i+k] = d1.s[k];

        temp[i+j]='\0';

        delete []d2.s;
        d2.s=temp;
}

//------------------------strrev----------------------------

void m_strrev(STRING &d)
{
        if(d.s[0]=='\0')
                return;

        char *p=d.s;
        char *q=p;
        char t;

        while(*q!='\0')
                q++;
        q--;

        while(p<q)
        {
                t=*p;
                *p=*q;
                *q=t;

                p++;
                q--;
        }
}

//--------------------------strupr--------------------------

void m_strupr(STRING &d)
{
        char *p=d.s;

        while(*p != '\0')
        {
                if(*p>='a' && *p<='z')
                        *p=*p^32;
                p++;
        }
}

//---------------------------strlwr-------------------------

void m_strlwr(STRING &d)
{
        char *p=d.s;

        while(*p != '\0')
        {
                if(*p>='A' && *p<='Z')
                        *p=*p^32;
                p++;
        }
}

//---------------------------strchr--------------------------

char* m_strchr(STRING &d, char ch)
{
        char *p=d.s;

        while(*p)
        {
                if(*p==ch)
                        return p;
                p++;
        }

        if(ch=='\0')
                return p;

        return nullptr;
}

//----------------------------strrchr-------------------------

char* m_strrchr(STRING &d, char ch)
{
        int len = m_strlen(d);
        char *p=d.s;
        int i;

        for(i=len;i>=0;i--)
        {
                if(p[i]==ch)
                        return &p[i];
        }

        return nullptr;
}

//----------------------------strstr--------------------------

int m_strstr(STRING &d,const char *sub)
{
        char *main = d.s;

        int i,j;

        if(sub[0]=='\0')
                return 1;

        for(i=0 ; main[i] ; i++)
        {
                for(j=0 ; sub[j] ; j++)
                {
                        if(main[i+j] != sub[j])
                                break;
                }

                if(sub[j] == '\0')
                        return 1;     // substring present
        }

        return 0;   // substring not present
}

//----------------------------strlen--------------------------

int m_strlen(STRING &d)
{
        char *p=d.s;

        int len;
        for(len=0;p[len];len++);

        return len;
}

int main()
{
    STRING s1,s2,s3;

    FILE *fp = fopen("data.txt","r");

    if(fp == NULL)
    {
        cout << "File Not Present" << endl;
        return 1;
    }

    char a[30],b[30];

    if(fscanf(fp,"%s %s",a,b) != 2)
    {
        cout << "File data is not sufficient" << endl;
        fclose(fp);
        return 1;
    }

    fclose(fp);

    s1 = a;
    s2 = b;

    cout << "\nOriginal Strings" << endl;
    cout << "s1 = ";
    s1.getData();
    cout << "s2 = ";
    s2.getData();


    // strcpy
    s3 = s1;
    m_strcpy(s3,s2);

    cout << "\nAfter strcpy" << endl;
    s3.getData();


    // strncpy
    s3 = s1;
    m_strncpy(s3,s2,3);

    cout << "\nAfter strncpy" << endl;
    s3.getData();


    // strcmp
    cout << "\nstrcmp result = " << m_strcmp(s1,s2) << endl;

    if(m_strcmp(s1,s2) == 0)
        cout << "Strings are same" << endl;
    else
        cout << "Strings are not same" << endl;


    // strncmp
    cout << "\nstrncmp result = " << m_strncmp(s1,s2,3) << endl;

    if(m_strncmp(s1,s2,3) == 0)
        cout << "Strings are same" << endl;
    else
        cout << "Strings are not same" << endl;


    // strcat
    s3 = s1;
    m_strcat(s3,s2);

    cout << "\nAfter strcat" << endl;
    s3.getData();


    // strncat
    s3 = s1;
    m_strncat(s3,s2,3);

    cout << "\nAfter strncat" << endl;
    s3.getData();


    // strrev
    s3 = s1;
    m_strrev(s3);

    cout << "\nAfter strrev" << endl;
    s3.getData();


    // strupr
    s3 = s1;
    m_strupr(s3);

    cout << "\nAfter strupr" << endl;
    s3.getData();


    // strlwr
    s3 = s1;
    m_strlwr(s3);

    cout << "\nAfter strlwr" << endl;
    s3.getData();


    // strchr
    s3 = s1;
    char *p1 = m_strchr(s3,'e');

    cout << "\nAfter strchr" << endl;

    if(p1 != nullptr)
        cout << p1 << endl;
    else
        cout << "Character Not Found" << endl;


    // strrchr
    char *p2 = m_strrchr(s3,'e');

    cout << "\nAfter strrchr" << endl;

    if(p2 != nullptr)
        cout << p2 << endl;
    else
        cout << "Character Not Found" << endl;


    // strstr
    cout << "\nAfter strstr" << endl;

    if(m_strstr(s1,"ll") == 1)
        cout << "Substring Found" << endl;
    else
        cout << "Substring Not Found" << endl;


    // strlen
    cout << "\nString length = " << m_strlen(s1) << endl;


    // operator []
    cout << "\nCharacter at index 0 = " << s1[0] << endl;


    // Assignment operator
    s3 = s1;

    cout << "\nAfter assignment operator" << endl;
    s3.getData();


    // Addition operator
    s3 = s1 + s2;

    cout << "\nAfter addition operator" << endl;
    s3.getData();


    // Comparison operators
    cout << "\nComparison Operators" << endl;

    cout << "s1 > s2  : " << (s1 > s2) << endl;
    cout << "s1 < s2  : " << (s1 < s2) << endl;
    cout << "s1 >= s2 : " << (s1 >= s2) << endl;
    cout << "s1 <= s2 : " << (s1 <= s2) << endl;
    cout << "s1 == s2 : " << (s1 == s2) << endl;
    cout << "s1 != s2 : " << (s1 != s2) << endl;

}