#include <iostream>
#include "todoManager.h"


int main() {
	try {
		todoManager manager;
		manager.run();
	}
	catch (const std::exception& e) {
		std::cerr << "程序发生异常" << e.what() << std::endl;
		return 1;
	}
	return 0;
}

