#include "DAGGraphIntegrationTests.cpp"
#include "DAGGraphUnitTests.cpp"

int main() {
	std::cout << "========================================" << std::endl;
	std::cout << "DAGGraph Test Suite - Starting..." << std::endl;
	std::cout << "========================================" << std::endl << std::endl;

	std::cout << "TEST: Running Unit tests" << std::endl;
	UnitTests::runUnitTests();

	std::cout << std::endl;
	std::cout << "TEST: Running Integration tests" << std::endl;
	IntegrationTests::runIntegrationTests();

	// Save test results
	std::cout << std::endl;
	std::cout << "========================================" << std::endl;
	std::cout << "Saving Test Results..." << std::endl;
	std::cout << "========================================" << std::endl;
	
	TestManager::getInstance().saveToMarkdown("TestResults.md");
	
	// Display final results
	std::cout << std::endl;
	std::cout << "========================================" << std::endl;
	std::cout << "FINAL RESULTS" << std::endl;
	std::cout << "Total Tests: " << TestManager::getInstance().getTotalCount() << std::endl;
	std::cout << "Executed: " << TestManager::getInstance().getExecutedCount() << std::endl;
	std::cout << "Passed: " << TestManager::getInstance().getPassCount() << std::endl;
	std::cout << "Failed: " << TestManager::getInstance().getFailCount() << std::endl;
	std::cout << "========================================" << std::endl;

	return (TestManager::getInstance().getFailCount() == 0) ? 0 : 1;
}