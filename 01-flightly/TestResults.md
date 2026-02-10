# Test Results

## Test Definitions

| Test ID | Test Title | Class Name | Test Description | Expected Result |
|---------|------------|------------|------------------|------------------|
| UT001 | Add Airport Test | DAGGraph | Tests adding airports to the graph and validates duplicate detection | Airports added successfully, duplicate throws exception |
| UT002 | Remove Airport Test | DAGGraph | Tests removing airports from the graph and validates error handling | Airports removed successfully, non-existent airport throws exception |
| UT003 | Add Flight Test | DAGGraph | Tests adding flights between airports with duplicate and invalid airport checks | Flights added successfully, duplicate and invalid airports rejected |
| UT004 | Remove Flight Test | DAGGraph | Tests removing flights from the graph and validates error handling | Flights removed successfully, non-existent flight throws exception |
| UT006 | Update Flight Test | DAGGraph | Tests updating flight information and validates error handling | Flight information updated successfully, non-existent flight throws exception |
| UT007 | Get Airport Test | DAGGraph | Tests retrieving airport information and validates error handling | Airport retrieved successfully, non-existent airport throws exception |
| UT008 | Get Flight Test | DAGGraph | Tests retrieving flight information and validates error handling | Flight retrieved successfully, non-existent flight throws exception |
| UT009 | Shortest Path Test | DAGGraph | Tests finding shortest path by cost using Dijkstra's algorithm | Correct shortest path found with minimum cost |
| UT010 | Shortest Path By Duration Test | DAGGraph | Tests finding shortest path by duration using Dijkstra's algorithm | Correct shortest path found with minimum duration |
| UT011 | CSV Persistence Test | DAGGraph | Tests saving and loading graph data from CSV files | Graph saved and loaded successfully with data integrity preserved |
| UT012 | Add Booking Test | DAGGraph | Tests adding a booking with valid route and passenger information | Booking created with valid ID, stored correctly |
| UT013 | Remove Booking Test | DAGGraph | Tests removing a booking by ID | Booking removed successfully, returns false for non-existent ID |
| UT014 | Search Bookings Test | DAGGraph | Tests fuzzy search through bookings by ID, name, and airports | Search returns correct matches for various queries |
| UT015 | Get All Bookings Test | DAGGraph | Tests retrieving all bookings from the system | Returns correct number of bookings |
| IT001 | Complete Flight Booking Workflow | DAGGraph | Tests complete workflow: create airports, add flights, find optimal route, book journey | Multi-city route found and validated successfully |
| IT002 | Data Persistence and Recovery | DAGGraph | Tests saving complex graph, clearing it, then reloading and verifying data integrity | Graph persisted and recovered with complete data integrity |
| IT003 | Dynamic Graph Modification | DAGGraph | Tests adding elements, modifying them, finding paths, then removing and verifying changes | Graph modifications handled correctly with path updates |
| IT004 | Complex Network Routing | DAGGraph | Tests pathfinding in large network with multiple possible routes and criteria | Optimal paths found correctly for both cost and duration in complex network |
| IT005 | Error Handling and Recovery | DAGGraph | Tests system's ability to handle various errors gracefully and continue operating | All errors handled properly without system corruption |
| IT006 | Multi-Criteria Optimization | DAGGraph | Tests finding optimal paths based on different criteria (cost vs duration) | Different optimal paths correctly identified for cost and duration |
| IT007 | Complete Booking Workflow | DAGGraph | Tests end-to-end booking workflow: search routes, create booking, search bookings, cancel | Full booking lifecycle works correctly |
| IT008 | Multiple Bookings Same Route | DAGGraph | Tests creating multiple bookings for the same route with different passengers | System handles multiple bookings correctly with unique IDs |

## Test Execution Results

- **Total Tests Defined**: 22
  - Unit Tests: 14
  - Integration Tests: 8
- **Tests Executed**: 22
- **Passed**: 22
- **Failed**: 0
- **Not Executed**: 0
- **Pass Rate**: 100%

### Execution Details

| Test ID | Test Title | Class Name | Arguments | Status | Actual Result |
|---------|------------|------------|-----------|--------|---------------|
| UT001 | Add Airport Test | DAGGraph | None | PASSED | All airports added, duplicate correctly rejected |
| UT002 | Remove Airport Test | DAGGraph | None | PASSED | Airport removed and re-added successfully, invalid removal rejected |
| UT003 | Add Flight Test | DAGGraph | None | PASSED | Flights added successfully, duplicates and invalid airports rejected |
| UT004 | Remove Flight Test | DAGGraph | None | PASSED | Flight removed and re-added successfully, invalid removal rejected |
| UT006 | Update Flight Test | DAGGraph | None | PASSED | Flight updated successfully, invalid update rejected |
| UT007 | Get Airport Test | DAGGraph | None | PASSED | Airports added successfully |
| UT008 | Get Flight Test | DAGGraph | None | PASSED | Flight added successfully |
| UT009 | Shortest Path Test | DAGGraph | None | PASSED | Shortest path by cost calculated correctly: JFK->ORD->LAX |
| UT010 | Shortest Path By Duration Test | DAGGraph | None | PASSED | Shortest path by duration calculated correctly: JFK->LAX direct |
| UT011 | CSV Persistence Test | DAGGraph | None | PASSED | Graph data saved and loaded successfully from CSV files |
| UT012 | Add Booking Test | DAGGraph | None | PASSED | Booking created and retrieved successfully |
| UT013 | Remove Booking Test | DAGGraph | None | PASSED | Booking removal works correctly |
| UT014 | Search Bookings Test | DAGGraph | None | PASSED | Search correctly finds bookings by various criteria |
| UT015 | Get All Bookings Test | DAGGraph | None | PASSED | getAllBookings returns correct count |
| IT001 | Complete Flight Booking Workflow | DAGGraph | None | PASSED | Complete workflow executed successfully with valid multi-city route |
| IT002 | Data Persistence and Recovery | DAGGraph | None | PASSED | Graph saved and recovered successfully with all data verified |
| IT003 | Dynamic Graph Modification | DAGGraph | None | PASSED | All graph modifications applied correctly with proper path updates |
| IT004 | Complex Network Routing | DAGGraph | None | PASSED | Optimal paths found in complex 10-airport network for multiple criteria |
| IT005 | Error Handling and Recovery | DAGGraph | None | PASSED | All error scenarios handled gracefully with system integrity maintained |
| IT006 | Multi-Criteria Optimization | DAGGraph | None | PASSED | Optimal paths correctly identified: connecting for cost, direct for duration |
| IT007 | Complete Booking Workflow | DAGGraph | None | PASSED | Complete booking workflow successful |
| IT008 | Multiple Bookings Same Route | DAGGraph | None | PASSED | Multiple bookings for same route handled correctly |
