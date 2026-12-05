"""FIFO dynamic 2-D convex hull with an O(1) perimeter query.

`pop()` removes the oldest pushed point.  Points may be pushed in any
order.  Duplicate and collinear points are supported.
"""

from __future__ import annotations

from collections import deque
from dataclasses import dataclass
from math import hypot, isfinite
from random import Random
from typing import Iterable, Iterator, Optional

Point = tuple[float, float]


def _distance(a: Point, b: Point) -> float:
    return hypot(a[0] - b[0], a[1] - b[1])


def _cross(a: Point, b: Point, c: Point) -> float:
    return (b[0] - a[0]) * (c[1] - a[1]) - (b[1] - a[1]) * (c[0] - a[0])


@dataclass(frozen=True, slots=True)
class _Node:
    key: Point
    priority: int
    left: Optional["_Node"] = None
    right: Optional["_Node"] = None
    first: Point = (0.0, 0.0)
    last: Point = (0.0, 0.0)
    path_length: float = 0.0


def _node(key: Point, priority: int, left: Optional[_Node] = None,
          right: Optional[_Node] = None) -> _Node:
    """Build a treap node and recompute its in-order path aggregate."""
    first = left.first if left else key
    last = right.last if right else key
    length = (left.path_length if left else 0.0) + (right.path_length if right else 0.0)
    if left:
        length += _distance(left.last, key)
    if right:
        length += _distance(key, right.first)
    return _Node(key, priority, left, right, first, last, length)


def _split(root: Optional[_Node], key: Point) -> tuple[Optional[_Node], Optional[_Node]]:
    """Persistent split into keys < key and keys > key (key is absent)."""
    if root is None:
        return None, None
    if root.key < key:
        middle, right = _split(root.right, key)
        return _node(root.key, root.priority, root.left, middle), right
    left, middle = _split(root.left, key)
    return left, _node(root.key, root.priority, middle, root.right)


def _merge(left: Optional[_Node], right: Optional[_Node]) -> Optional[_Node]:
    if left is None:
        return right
    if right is None:
        return left
    if left.priority < right.priority:
        return _node(left.key, left.priority, left.left, _merge(left.right, right))
    return _node(right.key, right.priority, _merge(left, right.left), right.right)


def _insert(root: Optional[_Node], key: Point, priority: int) -> _Node:
    if root is None:
        return _node(key, priority)
    if priority < root.priority:
        left, right = _split(root, key)
        return _node(key, priority, left, right)
    if key < root.key:
        return _node(root.key, root.priority, _insert(root.left, key, priority), root.right)
    return _node(root.key, root.priority, root.left, _insert(root.right, key, priority))


def _erase(root: Optional[_Node], key: Point) -> Optional[_Node]:
    if root is None:
        raise KeyError(key)
    if key == root.key:
        return _merge(root.left, root.right)
    if key < root.key:
        return _node(root.key, root.priority, _erase(root.left, key), root.right)
    return _node(root.key, root.priority, root.left, _erase(root.right, key))


def _before(root: Optional[_Node], key: Point) -> Optional[Point]:
    answer = None
    while root:
        if root.key < key:
            answer, root = root.key, root.right
        else:
            root = root.left
    return answer


def _after(root: Optional[_Node], key: Point) -> Optional[Point]:
    answer = None
    while root:
        if key < root.key:
            answer, root = root.key, root.left
        else:
            root = root.right
    return answer


def _contains(root: Optional[_Node], key: Point) -> bool:
    while root:
        if key == root.key:
            return True
        root = root.left if key < root.key else root.right
    return False


def _keys(root: Optional[_Node]) -> Iterator[Point]:
    stack: list[_Node] = []
    while root is not None or stack:
        while root is not None:
            stack.append(root)
            root = root.left
        root = stack.pop()
        yield root.key
        root = root.right


class _Chain:
    """One x-monotone hull chain; turn=+1 lower, turn=-1 upper."""

    __slots__ = ("root", "turn", "rng")

    def __init__(self, turn: int, rng: Random) -> None:
        self.root: Optional[_Node] = None
        self.turn = turn
        self.rng = rng

    def add(self, point: Point) -> None:
        old_root = self.root
        root = _insert(old_root, point, self.rng.getrandbits(64))
        previous = _before(root, point)
        following = _after(root, point)

        # If the new point is below/inside this chain, it changes nothing.
        if (previous is not None and following is not None and
                self.turn * _cross(previous, point, following) <= 0.0):
            self.root = old_root
            return

        # Otherwise it is on this chain.  Remove vertices hidden by it.
        while previous is not None:
            before_previous = _before(root, previous)
            if (before_previous is None or
                    self.turn * _cross(before_previous, previous, point) > 0.0):
                break
            root = _erase(root, previous)
            previous = before_previous

        following = _after(root, point)
        while following is not None:
            after_following = _after(root, following)
            if (after_following is None or
                    self.turn * _cross(point, following, after_following) > 0.0):
                break
            root = _erase(root, following)
            following = after_following

        self.root = root

    @property
    def length(self) -> float:
        return self.root.path_length if self.root else 0.0


class DynamicConvexHull:
    """Convex hull supporting arbitrary-order push and FIFO pop.

    The perimeter is maintained, rather than recomputed by `perimeter()`.
    Treaps make searches and individual edits expected O(log n).  A push that
    removes k old hull vertices costs expected O((k + 1) log n); over a run of
    pushes with no hull-vertex removals this is amortized expected O(log n) per
    push.  Removing an interior point is expected O(log n).  Removing a hull
    vertex can expose arbitrary interior points, so `pop()` then rebuilds in
    O(n log n).  `perimeter` is always O(1).
    """

    def __init__(self, points: Iterable[tuple[float, float]] = ()) -> None:
        rng = Random(0xC0FFEE)
        self._lower = _Chain(+1, rng)
        self._upper = _Chain(-1, rng)
        self._counts: dict[Point, int] = {}
        self._queue: deque[Point] = deque()
        for point in points:
            self.push(point)

    def __len__(self) -> int:
        """Number of pushed points, including duplicates."""
        return len(self._queue)

    @property
    def perimeter(self) -> float:
        """Current boundary length in O(1)."""
        return self._lower.length + self._upper.length

    def push(self, point: tuple[float, float]) -> None:
        p = (float(point[0]), float(point[1]))
        if not (isfinite(p[0]) and isfinite(p[1])):
            raise ValueError("point coordinates must be finite")

        self._queue.append(p)
        count = self._counts.get(p, 0)
        self._counts[p] = count + 1
        if count == 0:
            self._lower.add(p)
            self._upper.add(p)

    def _rebuild(self) -> None:
        self._lower.root = None
        self._upper.root = None
        for point in self._counts:
            self._lower.add(point)
            self._upper.add(point)

    def popleft(self) -> Point:
        """Remove and return the oldest point.

        This is fast for a duplicate or interior point.  If the point is a
        hull vertex, the hull is rebuilt because newly exposed vertices may
        have been anywhere among the interior points.
        """
        if not self._queue:
            raise IndexError("pop from empty DynamicConvexHull")
        point = self._queue.popleft()
        if self._counts[point] == 1:
            was_on_hull = (_contains(self._lower.root, point) or
                           _contains(self._upper.root, point))
            del self._counts[point]
            if was_on_hull:
                self._rebuild()
        else:
            self._counts[point] -= 1
        return point

    def pop(self) -> Point:
        """Alias for `popleft()`: remove and return the oldest point."""
        return self.popleft()

    def hull_points(self) -> list[Point]:
        """Hull vertices counterclockwise, starting at the leftmost vertex."""
        lower = list(_keys(self._lower.root))
        if len(lower) <= 1:
            return lower
        upper = list(_keys(self._upper.root))
        return lower + list(reversed(upper[1:-1]))
