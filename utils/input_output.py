def input_graph_and_node_coordinates(file_path):
    """
    Read a graph and node coordinates from a text file.

    File format:
        V
        E
        v0 u0 w0
        v1 u1 w1
        ...
        v{E-1} u{E-1} w{E-1}
        v0 lat0 lon0
        v1 lat1 lon1
        ...
        v{V-1} lat{V-1} lon{V-1}

    Returns:
        adj: list[list[tuple[int, float]]]
            Adjacency list (undirected). adj[i] = list of (neighbor, weight).
        coords: list[tuple[float, float]]
            coords[i] = (lat, lon) for vertex i.

    Raises:
        ValueError on format inconsistencies.
    """
    # Read non-empty, non-comment lines
    with open(file_path, "r", encoding="utf-8") as f:
        lines = [ln.strip() for ln in f if ln.strip() and not ln.strip().startswith("#")]

    it = iter(lines)
    try:
        V = int(next(it))
        E = int(next(it))
    except StopIteration:
        raise ValueError("File ended unexpectedly while reading V and E.")
    except ValueError as e:
        raise ValueError(f"Failed to parse V/E as integers: {e}")

    if V < 0 or E < 0:
        raise ValueError("V and E must be non-negative integers.")

    # Initialize adjacency list
    adj = [[] for _ in range(V)]

    # Read E edges: v u w
    for i in range(E):
        try:
            parts = next(it).split()
        except StopIteration:
            raise ValueError(f"Expected {E} edge lines, but file ended at edge {i}.")

        if len(parts) != 3:
            raise ValueError(f"Edge line {i} must have 3 fields: 'v u w'.")

        try:
            v = int(parts[0])
            u = int(parts[1])
            w = float(parts[2])
        except ValueError as e:
            raise ValueError(f"Failed parsing edge {i} fields: {e}")

        if not (0 <= v < V and 0 <= u < V):
            raise ValueError(f"Edge {i} has vertex out of range: ({v}, {u}) with V={V}.")

        # Undirected: add both ways. For directed graphs, remove the second append.
        adj[v].append((u, w))
        adj[u].append((v, w))

    # Read V coordinate lines: v lat lon
    coords = [None] * V
    for i in range(V):
        try:
            parts = next(it).split()
        except StopIteration:
            raise ValueError(f"Expected {V} coordinate lines, but file ended at coord {i}.")

        if len(parts) != 3:
            raise ValueError(f"Coordinate line {i} must have 3 fields: 'v lat lon'.")

        try:
            vid = int(parts[0])
            lat = float(parts[1])
            lon = float(parts[2])
        except ValueError as e:
            raise ValueError(f"Failed parsing coordinate line {i}: {e}")

        if not (0 <= vid < V):
            raise ValueError(f"Coordinate line {i} has vertex out of range: v={vid} with V={V}.")

        if coords[vid] is not None:
            raise ValueError(f"Duplicate coordinates for vertex {vid}.")
        coords[vid] = (lat, lon)

    # Final sanity check
    if any(c is None for c in coords):
        missing = [i for i, c in enumerate(coords) if c is None]
        raise ValueError(f"Missing coordinates for vertices: {missing}")

    return adj, coords
