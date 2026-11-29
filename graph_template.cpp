build_component = [&](int u) {
  visited[u] = 1;
  comp.push_back(u);
  for (auto &v : graph[u]) {
    if (!visited[v]) {
      build_component(v);
    }
  }
};

function<int(int)> cycle_detect = [&](int u) -> int {
  explored[u] = 1;
  for (auto &v : tgraph[u]) {
    if (explored[v] == 0) {
      cycle_detect(v);
    } else if (explored[v] == 1) {
      cycle_found = 1;
    }
  }
  explored[u] = 2;
  return 0;
};

// what do these two have in common?
// Take some action when processing a node
// Iterate over some container to get its neighbors
// Based on some condition, perform s
