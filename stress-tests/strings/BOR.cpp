#include "../utilities/template.h"
#include "../../content/strings/BOR.h"

int main() {
	init();
	const ll high = 1LL << 34;
	add(7);
	add(high);
	add(high);
	assert(find(1) == high + 1);
	emplace(high);
	assert(find(1) == high + 1);
	emplace(high);
	assert(find(1) == 6);
	cout << "Tests passed!\n";
}
