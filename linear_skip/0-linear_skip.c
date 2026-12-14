#include "search.h"

/**
 * linear_skip - searches for a value in a sorted skip list of integers
 * @head: pointer to the head of the skip list to search in
 * @value: value to search for
 *
 * Return: pointer on the first node where value is located,
 * or NULL if value is not present or if head is NULL
 */
skiplist_t *linear_skip(skiplist_t *head, int value)
{
	skiplist_t *prev, *cur, *end;

	if (head == NULL)
		return (NULL);

	/* 1. On avance sur la voie express tant que la valeur est plus petite */
	prev = head;
	cur = head->express;
	while (cur != NULL)
	{
		printf("Value checked at index [%lu] = [%d]\n", cur->index, cur->n);
		if (cur->n >= value)
			break;
		prev = cur;
		cur = cur->express;
	}

	/* 2. Borne de fin : le noeud express trouve, sinon le dernier noeud */
	end = cur;
	if (end == NULL)
		for (end = prev; end->next != NULL; end = end->next)
			;
	printf("Value found between indexes [%lu] and [%lu]\n",
	       prev->index, end->index);

	/* 3. Recherche lineaire classique entre les deux bornes */
	for (cur = prev; cur != NULL && cur->index <= end->index;
	     cur = cur->next)
	{
		printf("Value checked at index [%lu] = [%d]\n", cur->index, cur->n);
		if (cur->n == value)
			return (cur);
	}
	return (NULL);
}
