#include <iostream>
#include <cstdio>
#include <cstring>
using namespace std;

int fib[]={1,2,3,5,8,13,21,34,55,89,144};

struct HeaderInfo{
    char head[54];
    int offset;
    int width;
    int height;
};

void hide(const char*, const char*, const char*);
void extract(const char*,const char*);
char embed(int,int);
bool getbit(int);


int main(int a,char* f[])
{   
    if(strcmp(f[1],"-e")==0)
        hide(f[2],f[3],f[4]);
    else if(strcmp(f[1],"-d")==0)
        extract(f[2],f[3]);
    else if(strcmp(f[1],"-h")==0)
        cout<<"-e:\tEncrypt\t./project.exe <option> <input_bmp> <output_bmp> <output_txt>\n\n-d:\tDecrypt\t./project.exe <option> <input_bmp> <output_txt>\n";
    else
        cout<<"Invalid Arguments";
    return 0;
}

void hide(const char* infile, const char* outfile, const char* txt)
{
    FILE *input,*output,*msg;
    msg = fopen(txt, "rb");
    input = fopen(infile, "rb");
    output = fopen(outfile, "wb");
    if(!input || !output || !msg)
    {
        cout<<"Files not opened.";
        return;
    }
    HeaderInfo header;
    fread(header.head,1,54,input);
    fwrite(header.head,1,54,output);
    header.offset=*(int*)&header.head[10];
    header.width=*(int*)&header.head[18];
    header.height=*(int*)&header.head[22];
    fseek(msg,0,SEEK_END);
    size_t size=ftell(msg);
    if (((size+1)*8) > header.height * header.width * 3)
    {
        cout<<"The text is too long to hide in the image.";
        return;
    }
    fseek(msg,0,SEEK_SET);
    for(int i=0 ; i < header.offset-54 ; i++)
    {
        fputc(fgetc(input),output);
    }
    int bitindex = 0;
    int pad = (4-(header.width*3)%4)%4;
    char pix,ch;
    if(fread(&ch,1,1,msg) != 1) ch = 0;
    bool done=false;
    for(int y=0 ; y< header.height ; y++)
    {
        for(int x=0 ; x< header.width*3 ; x++)
        {
            fread(&pix,1,1,input);
            if(!done)
                pix=embed(pix,(ch>>(7-bitindex++))&1);            
            if(bitindex==8)
            {
                bitindex=0;
                if(!ch)
                    done = true;
                if(fread(&ch,1,1,msg) != 1) ch = 0;
            }

            fwrite(&pix,1,1,output);
        }
        for(int p = 0 ; p<pad ; p++)
        {
            fread(&pix,1,1,input);
            fwrite(&pix,1,1,output);
        }
    }
    
    fclose(input);
    fclose(output);
    fclose(msg);
    return;
}

char embed(int pix, int bit)
{
    for(int i = 0 ; i<=255 ; i++)
    {
        if((pix+i) <= 255 &&(getbit(pix+i)==bit)){
            pix+=i;
            return pix;}
        if((pix-i) >= 0 && (getbit(pix-i)==bit)){
            pix-=i;
            return pix;}
    }
    return char(pix);
}

bool getbit(int pix)
{

    for (int i = 10; i >= 0; i--)
    {
        if (fib[i] <= pix)
        {
            pix -= fib[i];
            if (fib[i] == 1) return true;
            i--;
        }
    }
    return false;
}

void extract(const char* infile, const char* outfile)
{
	FILE *file=fopen(infile,"rb");
    FILE *msg=fopen(outfile,"wb");
    if(!file || !msg)
    {
        cout<<"Error opening the files.";
        return;
    }
	char pix;
	HeaderInfo header;
	fread(header.head,1,54,file);
	header.offset=*(int*)&header.head[10];
	header.width=*(int*)&header.head[18];
	header.height=*(int*)&header.head[22];
	fseek(file,header.offset,SEEK_SET);
	char ch=0;
	int bitindex=0, pad = (4-(header.width*3)%4)%4;;

	for(int y = 0; y<header.height;y++){
		for(int x = 0;x<header.width*3;x++){
			fread(&pix,1,1,file);
			ch=(ch<<1)|getbit(pix);
			bitindex++;
			if(bitindex == 8){
				if(!ch){
                    fclose(file);
                    fclose(msg);
                    return;
                }
				fputc(ch,msg);
                ch=0;
				bitindex = 0;
			}}
		fseek(file,pad,SEEK_CUR);
		}
    fclose(file);
    fclose(msg);
    return;
}