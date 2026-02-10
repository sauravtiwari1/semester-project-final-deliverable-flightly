/**
    @author saphal
    @description This file maintains the code for a global TestManager Singleton instance and its related classes.
        TestManager allows registering, recording and saving test results in a markdown format. This allows for a dynamic test mapping system.
        I wrote it to generate the table for the test plan document automatically.

 */


#pragma once
#include <string>
#include <vector>
#include <fstream>
#include <iostream>
#include <memory>
#include <sstream>

enum class TestType {
	UNIT,
	INTEGRATION
};

struct TestResult {
	std::string testID;
	TestType testType;
	std::string testTitle;
	std::string className;
	std::vector<std::string> arguments;
	std::string testDescription;
	std::string expectedResult;
	bool passed;
	bool executed;
	std::string actualResult;

	TestResult(const std::string& id, TestType type, const std::string& title,
		const std::string& className, const std::vector<std::string>& args,
		const std::string& description, const std::string& expected)
		: testID(id), testType(type), testTitle(title), className(className),
		arguments(args), testDescription(description), expectedResult(expected),
		passed(false), executed(false), actualResult("") {}

	void recordPass(const std::string& actual = "") {
		executed = true;
		passed = true;
		actualResult = actual.empty() ? expectedResult : actual;
	}

	void recordFail(const std::string& actual = "Test failed") {
		executed = true;
		passed = false;
		actualResult = actual;
	}
};

class TestManager {
private:
	std::vector<std::shared_ptr<TestResult>> tests;
	static TestManager* instance;

	TestManager() {}

	std::string vectorToString(const std::vector<std::string>& vec) {
		if (vec.empty()) return "None";
		std::string result;
		for (size_t i = 0; i < vec.size(); i++) {
			result += vec[i];
			if (i < vec.size() - 1) result += ", ";
		}
		return result;
	}

public:
	static TestManager& getInstance() {
		if (instance == nullptr) {
			instance = new TestManager();
		}
		return *instance;
	}

	std::shared_ptr<TestResult> registerTest(TestType type, const std::string& id,
		const std::string& title, const std::string& className,
		const std::vector<std::string>& arguments, const std::string& description,
		const std::string& expected) {
		auto test = std::make_shared<TestResult>(id, type, title, className, arguments, description, expected);
		tests.push_back(test);
		return test;
	}

	void saveToMarkdown(const std::string& filename) {
		std::ofstream file(filename);
		if (!file.is_open()) {
			std::cerr << "Failed to open file: " << filename << std::endl;
			return;
		}

		file << "# Test Results\n\n";
		file << "## Test Definitions\n\n";
		file << "| Test ID | Test Title | Class Name | Test Description | Expected Result |\n";
		file << "|---------|------------|------------|------------------|------------------|\n";

		for (const auto& test : tests) {
			file << "| " << test->testID << " | "
				<< test->testTitle << " | "
				<< test->className << " | "
				<< test->testDescription << " | "
				<< test->expectedResult << " |\n";
		}

		file << "\n## Test Execution Results\n\n";

		// Summary statistics
		int totalTests = 0;
		int unitTests = 0;
		int integrationTests = 0;
		int passed = 0;
		int failed = 0;
		int notExecuted = 0;

		for (const auto& test : tests) {
			totalTests++;
			if (test->testType == TestType::UNIT) unitTests++;
			else integrationTests++;

			if (!test->executed) {
				notExecuted++;
			}
			else if (test->passed) {
				passed++;
			}
			else {
				failed++;
			}
		}

		file << "- **Total Tests Defined**: " << totalTests << "\n";
		file << "  - Unit Tests: " << unitTests << "\n";
		file << "  - Integration Tests: " << integrationTests << "\n";
		file << "- **Tests Executed**: " << (totalTests - notExecuted) << "\n";
		file << "- **Passed**: " << passed << "\n";
		file << "- **Failed**: " << failed << "\n";
		file << "- **Not Executed**: " << notExecuted << "\n";
		file << "- **Pass Rate**: " << ((totalTests - notExecuted) > 0 ? (passed * 100.0 / (totalTests - notExecuted)) : 0) << "%\n\n";

		// Detailed execution results table
		file << "### Execution Details\n\n";
		file << "| Test ID | Test Title | Class Name | Arguments | Status | Actual Result |\n";
		file << "|---------|------------|------------|-----------|--------|---------------|\n";

		for (const auto& test : tests) {
			std::string status;
			if (!test->executed) {
				status = "NOT EXECUTED";
			}
			else if (test->passed) {
				status = "PASSED";
			}
			else {
				status = "FAILED";
			}

			file << "| " << test->testID << " | "
				<< test->testTitle << " | "
				<< test->className << " | "
				<< vectorToString(test->arguments) << " | "
				<< status << " | "
				<< test->actualResult << " |\n";
		}

		if (failed > 0) {
			file << "\n### Failed Tests Details\n\n";
			for (const auto& test : tests) {
				if (test->executed && !test->passed) {
					file << "**" << test->testID << " - " << test->testTitle << "**\n";
					file << "- Description: " << test->testDescription << "\n";
					file << "- Expected: " << test->expectedResult << "\n";
					file << "- Actual: " << test->actualResult << "\n\n";
				}
			}
		}

		file.close();
		std::cout << "Test results saved to " << filename << std::endl;
	}

	void clear() {
		tests.clear();
	}

	int getPassCount() const {
		int count = 0;
		for (const auto& test : tests) {
			if (test->executed && test->passed) count++;
		}
		return count;
	}

	int getFailCount() const {
		int count = 0;
		for (const auto& test : tests) {
			if (test->executed && !test->passed) count++;
		}
		return count;
	}

	int getExecutedCount() const {
		int count = 0;
		for (const auto& test : tests) {
			if (test->executed) count++;
		}
		return count;
	}

	int getTotalCount() const {
		return static_cast<int>(tests.size());
	}

	std::vector<std::shared_ptr<TestResult>> getTests(TestType type) const {
		std::vector<std::shared_ptr<TestResult>> filtered;
		for (const auto& test : tests) {
			if (test->testType == type) {
				filtered.push_back(test);
			}
		}
		return filtered;
	}

	std::shared_ptr<TestResult> getTest(const std::string& id) {
		for (auto& test : tests) {
			if (test->testID == id) {
				return test;
			}
		}
		return nullptr;
	}
};

// Initialize static member
TestManager* TestManager::instance = nullptr;
