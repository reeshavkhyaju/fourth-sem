/* lab10_qn4.cpp - Simple example demonstrating linear search on an array.
   Returns the index of the found element or -1 if not found. */
#include <stdio.h>
	int linearSearch(int arr[], int n, int key) {
	for(int i = 0; i < n; i++) {
		if(arr[i] == key)
			return i; // return index
	}
	return -1; // not found
}
int main() {

	int arr[] = {5, 3, 8, 6, 2};
	int key = 6;
	int n = sizeof(arr)/sizeof(arr[0]);
	int result = linearSearch(arr, n, key);
	if(result != -1)
		printf("Element found at index %d\n", result);
	else
		printf("Element not found\n");
	return 0;
}
