#include <algorithm>
#include <array>
#include <cmath>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

namespace {
using Grid = std::vector<std::string>;
using TileId = std::uint64_t;

enum Side { Top, Right, Bottom, Left };
using Edges = std::array<std::string, 4>;

struct Tile {
    TileId id;
    Grid pixels;
};

std::vector<Tile> read_tiles(std::istream &input) {
    std::vector<Tile> tiles;
    std::unordered_set<TileId> ids;
    for (std::string line; std::getline(input, line);) {
        if (!line.empty() && line.back() == '\r')
            line.pop_back();
        if (line.empty())
            continue;
        if (line.compare(0, 5, "Tile ") == 0 && line.back() == ':') {
            const auto id_text = line.substr(5, line.size() - 6);
            if (id_text.empty() ||
                id_text.find_first_not_of("0123456789") != std::string::npos)
                throw std::runtime_error("Invalid tile ID");
            const TileId id = std::stoull(id_text);
            if (!ids.insert(id).second)
                throw std::runtime_error("Duplicate tile ID");
            tiles.push_back({id, {}});
        } else {
            if (tiles.empty() ||
                line.find_first_not_of(".#") != std::string::npos)
                throw std::runtime_error("Invalid tile row");
            tiles.back().pixels.push_back(line);
        }
    }
    if (tiles.empty() || tiles.front().pixels.size() < 3)
        throw std::runtime_error("Expected tiles at least 3 pixels wide");
    const auto size = tiles.front().pixels.size();
    for (const auto &tile : tiles) {
        if (tile.pixels.size() != size ||
            !std::all_of(
                tile.pixels.begin(), tile.pixels.end(),
                [size](const auto &row) { return row.size() == size; }))
            throw std::runtime_error("Expected equally sized square tiles");
    }
    return tiles;
}

Grid rotate(const Grid &grid) {
    const auto size = grid.size();
    Grid rotated(size, std::string(size, '.'));
    for (std::size_t row = 0; row < size; ++row)
        for (std::size_t col = 0; col < size; ++col)
            rotated[col][size - 1 - row] = grid[row][col];
    return rotated;
}

std::vector<Grid> orientations(Grid grid) {
    std::vector<Grid> result;
    for (int flip = 0; flip < 2; ++flip) {
        for (int turn = 0; turn < 4; ++turn) {
            if (std::find(result.begin(), result.end(), grid) == result.end())
                result.push_back(grid);
            grid = rotate(grid);
        }
        for (auto &row : grid)
            std::reverse(row.begin(), row.end());
    }
    return result;
}

Edges edges_of(const Grid &grid) {
    Edges edges{grid.front(), {}, grid.back(), {}};
    for (const auto &row : grid) {
        edges[Left] += row.front();
        edges[Right] += row.back();
    }
    return edges;
}

std::string edge_key(const std::string &edge) {
    return std::min(edge, std::string(edge.rbegin(), edge.rend()));
}

struct OrientedTile {
    std::size_t tile;
    Grid pixels;
    Edges edges;
    std::array<bool, 4> unmatched;
};

class Jigsaw {
  public:
    explicit Jigsaw(const std::vector<Tile> &tiles)
        : width_(static_cast<std::size_t>(std::sqrt(tiles.size()))),
          board_(tiles.size()), used_(tiles.size(), false) {
        if (width_ * width_ != tiles.size())
            throw std::runtime_error("Tile count is not a perfect square");

        std::unordered_map<std::string, std::unordered_set<std::size_t>> owners;
        std::vector<Edges> original_edges;
        for (std::size_t i = 0; i < tiles.size(); ++i) {
            original_edges.push_back(edges_of(tiles[i].pixels));
            for (const auto &edge : original_edges.back())
                owners[edge_key(edge)].insert(i);
        }
        const auto is_unmatched = [&owners](const auto &edge) {
            return owners.at(edge_key(edge)).size() == 1;
        };
        std::size_t unmatched_count = 0;
        for (const auto &edges : original_edges)
            unmatched_count +=
                std::count_if(edges.begin(), edges.end(), is_unmatched);
        // If unmatched edges fill the perimeter, no matchable edge can face
        // out.
        perimeter_is_unmatched_ = unmatched_count == 4 * width_;

        for (std::size_t i = 0; i < tiles.size(); ++i) {
            for (auto &pixels : orientations(tiles[i].pixels)) {
                auto edges = edges_of(pixels);
                std::array<bool, 4> unmatched;
                std::transform(edges.begin(), edges.end(), unmatched.begin(),
                               is_unmatched);
                variants_.push_back(
                    {i, std::move(pixels), std::move(edges), unmatched});
            }
        }
        if (!place(0))
            throw std::runtime_error("No valid tile arrangement found");
    }

    TileId corner_product(const std::vector<Tile> &tiles) const {
        const auto last = width_ - 1;
        TileId product = tiles[at(0, 0).tile].id;
        if (last != 0)
            product *= tiles[at(0, last).tile].id * tiles[at(last, 0).tile].id *
                       tiles[at(last, last).tile].id;
        return product;
    }

    Grid image() const {
        const auto inner = at(0, 0).pixels.size() - 2;
        Grid result(width_ * inner);
        for (std::size_t row = 0; row < width_; ++row)
            for (std::size_t col = 0; col < width_; ++col)
                for (std::size_t i = 0; i < inner; ++i)
                    result[row * inner + i].append(at(row, col).pixels[i + 1],
                                                   1, inner);
        return result;
    }

  private:
    const OrientedTile &at(std::size_t row, std::size_t col) const {
        return variants_[board_[row * width_ + col]];
    }

    bool place(std::size_t pos) {
        if (pos == board_.size())
            return true;
        const auto row = pos / width_, col = pos % width_;
        const std::array<bool, 4> outside{row == 0, col + 1 == width_,
                                          row + 1 == width_, col == 0};
        for (std::size_t i = 0; i < variants_.size(); ++i) {
            const auto &tile = variants_[i];
            if (used_[tile.tile] ||
                (row != 0 &&
                 tile.edges[Top] != at(row - 1, col).edges[Bottom]) ||
                (col != 0 && tile.edges[Left] != at(row, col - 1).edges[Right]))
                continue;
            bool fits = true;
            for (std::size_t side = 0; side < outside.size(); ++side) {
                if (tile.unmatched[side] != outside[side] &&
                    (tile.unmatched[side] || perimeter_is_unmatched_)) {
                    fits = false;
                    break;
                }
            }
            if (!fits)
                continue;
            board_[pos] = i;
            used_[tile.tile] = true;
            if (place(pos + 1))
                return true;
            used_[tile.tile] = false;
        }
        return false;
    }

    std::size_t width_;
    std::vector<std::size_t> board_;
    std::vector<bool> used_;
    std::vector<OrientedTile> variants_;
    bool perimeter_is_unmatched_;
};

std::size_t water_roughness(const Grid &image) {
    const Grid monster{
        "                  # ",
        "#    ##    ##    ###",
        " #  #  #  #  #  #   ",
    };
    std::vector<std::pair<std::size_t, std::size_t>> offsets;
    for (std::size_t row = 0; row < monster.size(); ++row)
        for (std::size_t col = 0; col < monster[row].size(); ++col)
            if (monster[row][col] == '#')
                offsets.emplace_back(row, col);

    std::size_t total = 0;
    for (const auto &row : image)
        total += std::count(row.begin(), row.end(), '#');

    const auto size = image.size();
    std::size_t most_marked = 0;
    for (const auto &grid : orientations(image)) {
        std::vector<bool> marked(size * size, false);
        for (std::size_t row = 0; row + monster.size() <= size; ++row) {
            for (std::size_t col = 0; col + monster.front().size() <= size;
                 ++col) {
                if (std::all_of(offsets.begin(), offsets.end(),
                                [&](const auto &offset) {
                                    return grid[row + offset.first]
                                               [col + offset.second] == '#';
                                })) {
                    // A pixel shared by multiple monsters only counts once.
                    for (const auto &[dr, dc] : offsets)
                        marked[(row + dr) * size + col + dc] = true;
                }
            }
        }
        most_marked =
            std::max(most_marked, static_cast<std::size_t>(std::count(
                                      marked.begin(), marked.end(), true)));
    }
    return total - most_marked;
}
} // namespace

int main() {
    try {
        std::ifstream input("inputs/day20.txt");
        if (!input || input.peek() == std::char_traits<char>::eof())
            throw std::runtime_error(
                "Missing, unreadable, or empty input: inputs/day20.txt");
        const auto tiles = read_tiles(input);
        const Jigsaw puzzle(tiles);
        std::cout << "Part 1: " << puzzle.corner_product(tiles) << '\n';
        std::cout << "Part 2: " << water_roughness(puzzle.image()) << '\n';
    } catch (const std::exception &error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
