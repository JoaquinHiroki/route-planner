import osmnx as ox
import networkx as nx
from typing import Tuple, List, Dict, Any

class MapService:
    def __init__(self):
        self.G = None
        self.location = "Tec de Monterrey campus Guadalajara, Zapopan, Jalisco, 45201, México"
        self.dist = 2000
        self.network_type = 'drive'

    def load_graph(self):
        """Loads the graph from OSMnx."""
        print(f"Loading graph for {self.location}...")
        try:
            self.G = ox.graph_from_address(self.location, dist=self.dist, network_type=self.network_type)
            self.G = ox.add_edge_speeds(self.G)
            self.G = ox.add_edge_travel_times(self.G)
            print("Graph loaded successfully.")
        except Exception as e:
            print(f"Error loading graph: {e}")
            raise e

    def initialize_cpp(self):
        if self.G is None:
            self.load_graph()
        
        adj = {}
        for u, v, data in self.G.edges(data=True):
            if u not in adj: adj[u] = []
            weight = data.get('travel_time', data.get('length', 1.0))
            adj[u].append((v, weight))
        
        coords = {}
        for n, data in self.G.nodes(data=True):
            coords[n] = (data['x'], data['y'])
        
        import route_planner_cpp
        self.pathfinder = route_planner_cpp.Pathfinder(adj, coords)
        print("C++ Pathfinder initialized.")

    def get_shortest_path(self, origin: Tuple[float, float], dest: Tuple[float, float], weight='travel_time') -> Dict[str, Any]:
        """
        Calculates the shortest path between two coordinates using C++ A*.
        """
        if self.G is None:
            self.load_graph()
            self.initialize_cpp()
        elif not hasattr(self, 'pathfinder'):
            self.initialize_cpp()

        orig_node = ox.nearest_nodes(self.G, origin[1], origin[0])
        dest_node = ox.nearest_nodes(self.G, dest[1], dest[0])

        try:
            route = self.pathfinder.a_star(orig_node, dest_node)
            
            if not route:
                return {"error": "No path found"}

            route_coords = []
            total_distance = 0.0
            
            for i, node in enumerate(route):
                point = self.G.nodes[node]
                route_coords.append((point['y'], point['x']))
                
                if i > 0:
                    prev_node = route[i-1]
                    edge_data = self.G.get_edge_data(prev_node, node)
                    if edge_data:
                        min_len = float('inf')
                        for key in edge_data:
                            length = edge_data[key].get('length', 0.0)
                            if length < min_len:
                                min_len = length
                        if min_len != float('inf'):
                            total_distance += min_len

            return {
                "route": route_coords,
                "total_distance_meters": total_distance,
                "origin_node": orig_node,
                "dest_node": dest_node,
                "weight_used": weight,
                "algorithm": "C++ A*"
            }
        except Exception as e:
            return {"error": str(e)}

map_service = MapService()
