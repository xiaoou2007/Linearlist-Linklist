#define _CRT_SECURE_NO_WARNINGS
#include<stdio.h>
#include<stdlib.h>
#include<assert.h>
#define OK 1
#define ERROR 0
typedef int ElemType;
typedef int Status;
typedef struct Linklist
{
	ElemType data;
	struct Linklist* next;
}Lnode, * linklist;//linklist是链表指针，Lnode是节点（结构体）

typedef struct DuLinklist
{
	ElemType data;
	struct DuLinklist* next, * prior;
}duLnode, * dulinklist;

typedef struct Polyomial
{
	int coef;
	int expo;
	struct Polyomial* next;
}term, * polyomial;


linklist Init_Lklist()
{
	linklist L = (linklist)malloc(sizeof(struct Linklist));
	L->next = NULL;
	return L;
}

int Is_emplist(linklist L)
{
	if (L->next == NULL)
		return 1;
	else
		return 0;
}

Status DestroyLklist(linklist L)
{
	Lnode* p;
	while (L)
	{
		p = L;
		L = L->next;
		free(p);
	}
	return OK;
}

Status ClearLklist(linklist L)
{
	Lnode *p, *q;
	p = L->next;
	while (p)
	{
		q = p->next;
		free(p);
		p = q;
	}
	L->next = NULL;
	return OK;
}

int listlength(linklist L)
{
	linklist p = L->next;
	int i = 0;
	while (p)
	{
		p = p->next;
		i++;
	}
	return i;
}

linklist Find_ielem(linklist L, int i)
{
	int j = 0;
	linklist p = L;
	while (p && j < i)
	{
		p = p->next;
		j++;
	}
	if (!p || j > i)
		return ERROR;
	return p;
}

Lnode* Locate_elem(linklist L, ElemType x)
{
	linklist p = L->next;
	while (p && p->data != x)
	{
		p = p->next;
	}
	return p;
}

Status Insert_elem(linklist L, int i, ElemType x)
{
	int j = 0;
	linklist p = L;
	while (p && j < i - 1)
	{
		p = p->next;
		j++;
	}
	if (!p || j > i - 1)
		return ERROR;
	Lnode* s = (linklist)malloc(sizeof(Lnode));
	s->data = x;
	s->next = p->next;
	p->next = s;
	return OK;
}

Status Delete_elem(linklist L, int i)
{
	int j = 0;
	linklist p = L;
	while (p->next && j < i - 1)
	{ 
		p = p->next;
		j++;
	}
	if (!(p->next) || j > i - 1)
		return ERROR;
	linklist q = p->next;
	p->next = q->next;
	free(q);
	return OK;
}

linklist Createlist_H(int n)
{
	int i;
	linklist L = Init_Lklist();
	for (i = 0; i < n; i++)
	{
		Lnode* p = (linklist)malloc(sizeof(Lnode));
		scanf("%d", &p->data);
		p->next = L->next;
		L->next = p;
	}
	return L;
}

linklist Createlist_R(int n)
{
	int i;
	linklist L = Init_Lklist();
	Lnode* r = L;
	for (i = 0; i < n; i++)
	{
		Lnode* p = (linklist)malloc(sizeof(Lnode));
		scanf("%d", &p->data);
		r->next = p;
		r = p;
	}
	r->next = NULL;
	return L;
}


linklist Create_circlelk(linklist L)
{
	assert(L);
	linklist p = L;
	while (p->next)
	{
		p = p->next;
	}
	p->next = L;
	return p;
}

linklist Connect_circullk(linklist cL1, linklist cL2)
{
	linklist p = cL1->next;
	p->next = cL2->next->next;
	free(cL2->next);
	cL2->next = p;
	return cL2;
} 

Status Insert_Dulinklist(dulinklist L, int i)
{
	int j = 0;
	dulinklist p = L;
	while (p && j < i)
	{
		p = p->next;
		j++;
	}
	if (!p && j > i)
		return ERROR;
	duLnode* s = (duLnode*)malloc(sizeof(duLnode));
	s->prior = p->prior;
	p->prior->next = s;
	s->next = p;
	p->prior = s;
	return OK;
}

Status Delete_Dulinklist(dulinklist L, int i)
{
	int j = 0;
	dulinklist p = L;
	while (p && j < i);
	{
		p = p->next;
		j++;
	}
	if (!p || j > i)
		return ERROR;
	p->prior->next = p->next;
	p->next->prior = p->prior;
	free(p);
	return OK;
}

linklist Combine_Linklist(linklist La, linklist Lb)
{
	int i = 1;
	linklist p1 = La->next;
	linklist p2 = Lb->next;
	while (p1 && p2)
	{
		if (p1->data <= p2->data)
		{
			p1 = p1->next;
			i++;
		}
		else if (p1->data > p2->data)
		{
			Insert_elem(La, i, p2->data);
			p2 = p2->next;
			i++;
		}
	}
	if (p2 == NULL)
		return La;
	else
	{
		while (p2)
		{
			Insert_elem(La, i, p2->data);
			p2 = p2->next;
			i++;
		}
		return La;
	}
}


polyomial Create_poly(int n)
{
	int i = 0;
	polyomial P = (polyomial)malloc(sizeof(term));
	polyomial p = P;
	while (i < n)
	{
		p->next = (term*)malloc(sizeof(term));
		p = p->next;
		scanf("%d %d", &p->coef, &p->expo);
		i++;
	}
	p->next = NULL;
	return P;
}

Status Insert_term(polyomial P, int i, int coef, int expo)
{
	int j = 0;
	polyomial p = P;
	while (p && j < i - 1)
	{
		p = p->next;
		j++;
	}
	if (!p || j > i - 1)
		return ERROR;
	term* s = (term*)malloc(sizeof(term));
	s->next = p->next;
	p->next = s;
	s->coef = coef;
	s->expo = expo;
	return OK;
}

polyomial Calculate_poly(polyomial P1, polyomial P2)
{
	int i = 1;
	polyomial p1 = P1->next;
	polyomial p2 = P2->next;
	while (p1 && p2)
	{
		if (p1->expo > p2->expo)
		{
			p1 = p1->next;
			i++;
		}
		else if (p1->expo < p2->expo)
		{
			Insert_term(P1,i, p2->coef, p2->expo);
			p2 = p2->next;
			i++;
		}
		else//p1->expo == p2->expo
		{
			p1->coef += p2->coef;
			p1 = p1->next;
			p2 = p2->next;
			i++;
		}
	}
	if (p1 == NULL)
	{
		while (p2)
		{
			Insert_term(P1, i, p2->coef, p2->expo);
			p2 = p2->next;
			i++;
		}
		return P1;
	}
	else
		return P1;
}



int isPalindrome(Lnode* head)
{
	int i = 0;
	int n = 0;
	Lnode* p = head->next;
	while (p)
	{
		n++;
		p = p->next;
	}
	head = head->next;
	int arr[10000] = { 0 };
	for (i = 0; i < (n / 2); i++)
	{
		arr[i] = head->data;
		head = head->next;
	}
	if (n % 2 == 1)
	{
		head = head->next;
	}
	for (i = i - 1; i >= 0; i--)
	{
		if (arr[i] != head->data)
		{
			return 0;
		}
		head = head->next;
	}
	return 1;
}


int main()
{
	linklist L = Createlist_R(4);
	int flag = isPalindrome(L);
	printf("%d", flag);
	return 0;
}