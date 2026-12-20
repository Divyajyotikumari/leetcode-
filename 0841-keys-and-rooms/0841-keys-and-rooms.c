void dfs(int** rooms, int roomsSize, int* roomsColSize,
         int room, int* visited) {

    visited[room] = 1;

    for (int i = 0; i < roomsColSize[room]; i++) {
        int key = rooms[room][i];

        if (!visited[key]) {
            dfs(rooms, roomsSize, roomsColSize, key, visited);
        }
    }
}

bool canVisitAllRooms(int** rooms, int roomsSize, int* roomsColSize) {

    int* visited = (int*)calloc(roomsSize, sizeof(int));

    dfs(rooms, roomsSize, roomsColSize, 0, visited);

    for (int i = 0; i < roomsSize; i++) {
        if (!visited[i]) {
            free(visited);
            return false;
        }
    }

    free(visited);
    return true;
}