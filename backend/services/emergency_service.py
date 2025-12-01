import osmnx as ox
import route_planner_cpp
from .map_service import map_service
import networkx as nx

class EmergencyService:
    def __init__(self):
        self.hospitals = []
        self.hospital_nodes = []
        self.kdtree = None
        self.pathfinder = None

    def initialize(self):
        if map_service.G is None:
            map_service.load_graph()
        
        print("Finding hospitals...")
        try:
            tags = {'amenity': ['hospital', 'clinic', 'doctors'], 'healthcare': ['hospital', 'clinic']}
            self.hospitals = ox.features_from_address(map_service.location, tags=tags, dist=10000)
            
            self.hospital_nodes = []
            for _, row in self.hospitals.iterrows():
                centroid = row.geometry.centroid
                node = ox.nearest_nodes(map_service.G, centroid.x, centroid.y)
                self.hospital_nodes.append(node)
            
            self.hospital_nodes = list(set(self.hospital_nodes))
            print(f"Found {len(self.hospital_nodes)} hospital nodes.")

            hospital_points = []
            for node in self.hospital_nodes:
                data = map_service.G.nodes[node]
                hospital_points.append((node, (data['x'], data['y'])))
            
            self.kdtree = route_planner_cpp.KDTree(hospital_points)
            print("Hospital KD-Tree built.")

            adj = {}
            for u, v, data in map_service.G.edges(data=True):
                if u not in adj: adj[u] = []
                weight = data.get('travel_time', data.get('length', 1.0))
                adj[u].append((v, weight))
            
            coords = {}
            for n, data in map_service.G.nodes(data=True):
                coords[n] = (data['x'], data['y'])
            
            self.pathfinder = route_planner_cpp.Pathfinder(adj, coords)
            print("Pathfinder initialized.")

        except Exception as e:
            print(f"Error initializing Emergency Service: {e}")
            import traceback
            traceback.print_exc()

    def get_nearest_hospital_route(self, lat: float, lon: float):
        if self.kdtree is None:
            print("KDTree not initialized, initializing now...")
            self.initialize()
            
        if self.kdtree is None:
             return {"error": "Failed to initialize emergency service (no hospitals found or graph error)"}
        
        nearest_hospital_node = self.kdtree.nearest_neighbor(lon, lat)
        
        if nearest_hospital_node == -1:
            return {"error": "No hospital found"}

        user_node = ox.nearest_nodes(map_service.G, lon, lat)
        
        path = self.pathfinder.a_star(user_node, nearest_hospital_node)
        
        if not path:
            return {"error": "No route found to nearest hospital"}
            
        route_coords = []
        total_distance = 0.0
        
        for i, node in enumerate(path):
            point = map_service.G.nodes[node]
            route_coords.append((point['y'], point['x']))
            
            if i > 0:
                prev_node = path[i-1]
                edge_data = map_service.G.get_edge_data(prev_node, node)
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
            "hospital_node": nearest_hospital_node,
            "user_node": user_node
        }

    def get_voronoi_polygons(self):
        if not self.hospitals.empty:
            from scipy.spatial import Voronoi
            import numpy as np
            from shapely.geometry import Polygon, box
            
            points = []
            for _, row in self.hospitals.iterrows():
                centroid = row.geometry.centroid
                points.append([centroid.x, centroid.y])
            
            if len(points) < 3:
                return []
            
            vor = Voronoi(points)
            
            if 'bbox' in map_service.G.graph:
                west, south, east, north = map_service.G.graph['bbox']
            else:
                xs = [data['x'] for _, data in map_service.G.nodes(data=True)]
                ys = [data['y'] for _, data in map_service.G.nodes(data=True)]
                west, east = min(xs), max(xs)
                south, north = min(ys), max(ys)
            
            bbox = box(west, south, east, north)
            
            polygons = []
            
            for region_index in vor.point_region:
                region = vor.regions[region_index]
                if -1 in region or not region:
                    continue
                
                polygon_points = [vor.vertices[i] for i in region]
                
                if len(polygon_points) >= 3:
                    leaflet_poly = [[float(p[1]), float(p[0])] for p in polygon_points]
                    polygons.append({
                        "hospital_idx": int(region_index),
                        "polygon": leaflet_poly
                    })
            
            return {
                "polygons": polygons,
                "hospitals": [[float(p[1]), float(p[0])] for p in points]
            }
        return {}

emergency_service = EmergencyService()
