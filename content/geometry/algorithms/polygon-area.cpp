/*
 *Description:* Get the area of a polygon
 - If you want the double of the area, just enable the flag
 *Requires:* `geometry/primitives/point-2d.cpp`
 *Status:* Stress-tested, highly tested
*/
template<typename T>
T polygon_area(vector<point2d<T>> P, bool x2 = 0) {
  if (P.size() < 3) return (T)0;
  T area = 0;
  for(int i = 0; i < P.size()-1; ++i)
    area += P[i]^(P[i+1]);
  // Si el primer punto se repite, sacar:
  area += (P.back())^(P.front());
  return abs(area)/ (x2 ? 1 : 2);
}
