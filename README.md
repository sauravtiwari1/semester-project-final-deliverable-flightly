# Flightly

Air travel networks are complex systems with thousands of routes and potential transits.
The goal of FlightRoute Manager is to design a program that finds the best possible flight
path between two airports — including connecting flights — when a direct flight does not
exist. Flighty is the solution to the problem. The application represents airports and
flights as nodes and edges in a Directed Weighted Graph (DAG). Weights correspond to
cost or travel time. A pathfinding algorithm (Dijkstra’s Algorithm or DAG Shortest Path
which we have not decided on) selects the optimal route automatically. During our
hackathon trip to Princeton last year, we wondered how quickly airline ticketing websites
were able to calculate flights with connecting flights under so many filters such as cost,
flight time, flight duration, and so on

This project contains a DAG( directed acyclic graph) engine that uses Djikstra's Algorithm and priority queues to add, remove, update, and delete flights, airports, and booking data.

![Screenshot of the flightly menu screen](image.png)

# Data and algorithms
The engine uses CSV as its persistent data source and uses Djikstra's algorithm to find the shortest path based on two heuristics: `cost` and `duration`. The DAG stores adjancency list, airports ( as vertex ), flights ( as edges ), and bookings.

# Rendering
Rendering is straightforward with a intresting approach for the `findRoutes` option. For each screen change ( menu -> add flight -> other screens ), the programm clears the screen instead of adding 100 newlines ( the traditional approach ) to ensure that the text is aligned to the top left of the terminal.

For the `findRoutes` option, we display a list of airports and a search functionality. The search is a simple fuzzy search on airport codes. As the user types, the list is rerendered giving a real-time feedback feel to the terminal application. To ensure there is no flickering, we call the underlying windows terminal api to clear the screen instead of using the usual `system("cls")` command and only rerender on keyboard press.

![alt text](image-1.png)

# Contributors

- Saurav Tiwari
- Saphal Poudyal    
- Abhay Thapa
