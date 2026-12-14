#include "sort.h"

/**
 * swap_print - swaps two integers of the array and prints the array
 * @array: the whole array (printed after the swap)
 * @size: number of elements in @array
 * @a: index of the first element
 * @b: index of the second element
 */
void swap_print(int *array, size_t size, size_t a, size_t b)
{
	int tmp;

	tmp = array[a];
	array[a] = array[b];
	array[b] = tmp;
	print_array(array, size);
}

/**
 * sift_down - moves a node down the heap until both children are smaller
 * @array: the array representing the heap
 * @size: number of elements in @array (used for printing)
 * @root: index of the node to sift down
 * @end: number of elements that belong to the heap
 */
void sift_down(int *array, size_t size, size_t root, size_t end)
{
	size_t largest, left, right;

	largest = root;
	left = 2 * root + 1;
	right = 2 * root + 2;
	if (left < end && array[left] > array[largest])
		largest = left;
	if (right < end && array[right] > array[largest])
		largest = right;
	if (largest != root)
	{
		swap_print(array, size, root, largest);
		sift_down(array, size, largest, end);
	}
}

/**
 * heap_sort - sorts an array of integers in ascending order
 * using the sift-down heap sort algorithm
 * @array: the array to sort
 * @size: number of elements in @array
 */
void heap_sort(int *array, size_t size)
{
	size_t i;

	if (array == NULL || size < 2)
		return;
	/* 1. construire le tas max : on part du dernier parent */
	for (i = size / 2; i > 0; i--)
		sift_down(array, size, i - 1, size);
	/* 2. extraire le maximum a la fin, puis reparer le tas */
	for (i = size - 1; i > 0; i--)
	{
		swap_print(array, size, 0, i);
		sift_down(array, size, 0, i);
	}
}
