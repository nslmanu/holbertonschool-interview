#include <math.h>
#include "../search.h"

/**
 * create_skiplist - builds a skip list from a sorted array
 * (local test helper: the checker uses its own version)
 * @array: sorted array of integers
 * @size: number of elements
 *
 * Return: pointer to the head of the list, or NULL
 */
skiplist_t *create_skiplist(int *array, size_t size)
{
	skiplist_t *list = NULL, *node, *last_exp = NULL;
	size_t i, step;

	if (array == NULL || size == 0)
		return (NULL);
	step = (size_t)sqrt(size);
	for (i = size; i > 0; i--)
	{
		node = malloc(sizeof(*node));
		if (node == NULL)
		{
			free_skiplist(list);
			return (NULL);
		}
		node->n = array[i - 1];
		node->index = i - 1;
		node->next = list;
		node->express = NULL;
		list = node;
	}
	for (node = list; node != NULL; node = node->next)
		if (node->index % step == 0)
		{
			if (last_exp != NULL)
				last_exp->express = node;
			last_exp = node;
		}
	return (list);
}

/**
 * print_skiplist - prints the list and its express lane
 * @list: pointer to the head of the list
 */
void print_skiplist(const skiplist_t *list)
{
	const skiplist_t *node;

	printf("List :\n");
	for (node = list; node != NULL; node = node->next)
		printf("Index[%lu] = [%d]\n", node->index, node->n);
	printf("\nExpress lane :\n");
	for (node = list; node != NULL; node = node->express)
		printf("Index[%lu] = [%d]\n", node->index, node->n);
	printf("\n");
}

/**
 * free_skiplist - frees a skip list
 * @list: pointer to the head of the list
 */
void free_skiplist(skiplist_t *list)
{
	skiplist_t *tmp;

	while (list != NULL)
	{
		tmp = list->next;
		free(list);
		list = tmp;
	}
}
