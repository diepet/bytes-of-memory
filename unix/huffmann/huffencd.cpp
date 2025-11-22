#include <iostream.h>
#include <fstream.h>
#include <stdlib.h>
#include <assert.h>
#include "bitarray.h"
#include "bitarray.cpp" //
#include "hufftree.h"
#include "hufftree.cpp" //
#include "sstring.h"
#include "prqueue.h"
#include "array.h"

const int NCHAR = 256;
const char MAX_SIZE_WORD = 8;

class HuffEncode {
public:
		  HuffEncode(void) : file_name(), file_coded(), ht(),
				     num_freq(NCHAR, 0),
				     huffcode(NCHAR, 0) { }
		  HuffEncode(string fn, string fc) : file_name(fn),
						     file_coded(fc), ht(),
						     num_freq(NCHAR, 0),
						     huffcode(NCHAR, 0) { }
		  HuffEncode(const HuffEncode &x) : file_name(x.file_name),
						    file_coded(x.file_coded),
						    ht(x.ht),
						    num_freq(x.num_freq),
						    huffcode(NCHAR, 0) { }
		  HuffEncode& Files(string fn, string fc);
		  HuffEncode& BuildTree(void);
		  HuffEncode& Compress(void);
//protected:
		  string file_name;
		  string file_coded;
		  HuffTree ht;
		  Array<long> num_freq;
		  int num_car;
		  Array<BitArray> huffcode;

		  void ReadFrequences(void);
		  void ReadNumberOfCharacters(void);
		  void HuffmannAlgorithm(void);
		  void BuildCode(tree_node root, const BitArray &temp);
};

void main(void)
{
   HuffEncode a("diego2", "diego.out");
   a.BuildTree();
   HuffNode *p;
   int n;
   p = a.ht.Inorder(n);
   for(int i=0; i<n; i++) cout << p[i].freq << ' ' << (char) p[i].ch << endl;
   a.Compress();
   cout << endl;
   for( i='1'; i<='9'; i++)
     cout << a.huffcode[i] << endl;
   cout << endl;
}

HuffEncode& HuffEncode::Files(string fn, string fc)
{
    file_name = fn;
    file_coded = fc;
    return *this;
}

HuffEncode& HuffEncode::BuildTree(void)
{
    if(!ht.Size() && file_name.length() > 0) {
	 ReadFrequences();
	 ReadNumberOfCharacters();
	 HuffmannAlgorithm();
    }
    return *this;
}

HuffEncode& HuffEncode::Compress(void)
{
    unsigned char byte;
    ifstream rf(file_name, ios::in | ios::binary);
    ofstream wf(file_coded, ios::out | ios::binary);
    int i, j, k;
    if(!rf) {
	cerr << endl << "Errore Aperuta file : " << file_name << endl;
	exit(-1);
    }
    if(!wf) {
	cerr << endl << "Errore Aperuta file : " << file_coded << endl;
	exit(-1);
    }

    if(num_car == 0) BuildTree();

    BitArray temp;
    BuildCode(ht.Root(), temp);
//    while

    return *this;
}

void HuffEncode::ReadFrequences(void)
{
    ifstream rf(file_name, ios::in | ios::binary);
    if(!rf) {
	cerr << endl << "Errore Aperuta file : " << file_name << endl;
	exit(-1);
    }
    int ch;
    while(1) {
	ch = rf.get();
	if(ch != -1)  num_freq[ch]++;
	else break;
    }
    rf.close();
}

void HuffEncode::ReadNumberOfCharacters(void)
{
    num_car = 0;
    for(int i=0; i<NCHAR; i++)
       if(num_freq[i])
	   num_car++;
}

void HuffEncode::HuffmannAlgorithm(void)
{
    if(num_car) {
	int i;
	HuffNode temp;
	MinPqueue<HuffTree> pq(num_car);
	HuffTree lead;
	for(i=0; i<NCHAR; i++) {
	     if(num_freq[i]) {
		 temp.Frequence(num_freq[i]);
		 temp.Character(i);
		 lead = temp;
		 pq.Insert(lead);
	     }
	}
	HuffTree x, y;
	HuffNode a, b;
	temp.Character(-1);
	while(pq.NumberElements() != 1) {
	    x = pq.ExtractMin();
	    y = pq.ExtractMin();
	    a = x[x.Root()];
	    b = y[y.Root()];
	    temp.Frequence(a.Frequence() + b.Frequence());
	    ht = temp;
	    ht.InsertLeft(ht.Root(), x);
	    ht.InsertRight(ht.Root(), y);
	    pq.Insert(ht);
	}
    }
}

/*
void HuffEncode::HuffmannAlgorithm(void)
{
    if(num_car) {
	int i;
	HuffNode temp;
	MinPqueue<HuffTree *> pq(num_car);
	HuffTree *lead;
	for(i=0; i<NCHAR; i++) {
	     if(num_freq[i]) {
		 temp.Frequence(num_freq[i]);
		 temp.Character(i);
		 lead = new HuffTree(temp);
		 pq.Insert(lead);
	     }
	}
	HuffTree *x, *y, *z;
	HuffNode a, b;
	temp.Character(-1);
	while(pq.NumberElements() != 1) {
	    x = pq.ExtractMin();
	    y = pq.ExtractMin();
	    a = (*x)[x->Root()];
	    b = (*y)[y->Root()];
	    temp.Frequence(a.Frequence() + b.Frequence());
	    z = new HuffTree(temp);
	    z->InsertLeft(z->Root(), x);
	    z->InsertRight(z->Root(), y);
	    pq.Insert(z);
	}
	ht = z;
    }
}
 */
void HuffEncode::BuildCode(tree_node root, const BitArray &temp)
{
    if(ht.IsLead(root)) {
	HuffNode info = ht[root];
	huffcode[info.Character()] = temp;
    } else {
	BitArray temp2 = temp;
	temp2.ModifySize(temp2.Length() + 1);
	temp2.SetBit(temp2.Length() - 1, 0);
	BuildCode(ht.Left(root), temp2);
	temp2.SetBit(temp2.Length() - 1, 1);
	BuildCode(ht.Right(root), temp2);
    }
}