#include "../../include/util.h"
#include<iostream>
#include<cstring> //to compare two strings without case sensitivity
#include<cctype>  //to convert some specific required character in lower case
using namespace std;
// Primitive helper utilities, clamping, and screen control

int clampInt(int val, int minVal,int maxVal) 
{
  if(val < minVal)
   val = minVal;
   if(val > maxVal)
   val = maxVal;
   return val;
}    //this function will keep the value in range
void trimWhitespace(char* str)
{
 if(str == NULL )
 return ;
 size_t length , start,end;
 length = strlen(str);// strlen() this function will count the total no. of  characters 
 start =0;
 // for checking space we willl use built in function that is isspace()
 while ( (start < length) && ( isspace((unsigned char)str[start]) ))
 {
 start= start +1;
 }
 end = length;
 while ( (end >start) && ( isspace((unsigned char)str[end-1]) ) ) 
 {
 end = end-1;
 }
 size_t newlength= end - start;
 if ( start > 0 )
 memmove(str, str+start , newlength);//built in function for shifting the dtring to start
 str[newlength] = '\0';
}

bool stringEquals(const char* a, const char* b) {
if (a == NULL || b == NULL) 
return false;
int i=0;
while( a[i] != '\0' && b[i] != '\0')
{
if (tolower(static_cast<unsigned char>(a[i])) != tolower(static_cast<unsigned char>(b[i])) )
return false ;
i++;
}
return (a[i] == '\0' && b[i] == '\0' );
} // this function use tolower function for checking both string irrespective of case sensitivity
void printHeader(const char* title) {
cout << endl;
cout<<"======================================================================"<<endl;
cout << "  " << (title != NULL ? title : "") <<endl;
cout<<"======================================================================"<<endl;
}
void clearScreen(){
cout << "\033[2J\033[H";
}













   
