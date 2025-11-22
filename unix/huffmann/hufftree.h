#ifndef _HUFFTREE_H
#define _HUFFTREE_H

#include "tree.h"

class HuffNode {
public:
	     HuffNode(long f = 0, int c = -1) : freq(f), ch(c) { }
	     HuffNode& Character(int c) { ch = c; return *this; }
	     int Character(void) const { return ch; }
	     HuffNode& Frequence(long f) { freq = f; return *this;}
	     long Frequence(void) const { return freq; }
	     int operator == (const HuffNode &x) {
		 return freq == x.freq && ch == x.ch;
	     }
	     int operator < (const HuffNode &x) {
		 return freq < x.freq;
	     }
	     int operator > (const HuffNode &x) {
		 return freq > x.freq;
	     }
//protected:
	     long freq;
	     int ch;
};

class HuffTree : public Tree<HuffNode> {
public:
	     HuffTree(void) : Tree<HuffNode>() { }
	     HuffTree(HuffNode item) : Tree<HuffNode>(item) { }
	     HuffTree(const HuffTree &x) : Tree<HuffNode>(x) { }
	     HuffTree& operator = (const HuffTree &);
	     int operator < (const HuffTree &) const;
	     int operator == (const HuffTree &) const;
	     int operator > (const HuffTree &) const;
};

#endif