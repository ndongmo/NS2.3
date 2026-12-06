#include "TileGrid.h"
#include "Tile.h"
#include <algorithm>
#include <vector>
#include <cmath>

TileGrid::TileGrid() = default;

TileGrid::~TileGrid() = default;

void TileGrid::init(int width, int height)
{
    m_width = width;
    m_height = height;
    m_tiles.clear();
    if (width <= 0 || height <= 0) {
        m_grid.clear();
    }
    else {
        m_grid.assign(width * height, nullptr);
    }
}

Tile* TileGrid::addTile(std::unique_ptr<Tile> newTile) {
    return placeTile(std::move(newTile));
}

Tile* TileGrid::copyTile(const Tile* tileTemplate) {
    if (!tileTemplate) return nullptr;
    return placeTile(std::make_unique<Tile>(*tileTemplate));
}

void TileGrid::resolveOverlaps(int areaX, int areaY, int areaW, int areaH, Tile* ignoreTile)
{
    int areaRight = areaX + areaW;
    int areaBottom = areaY + areaH;

    // 1. Collect unique overlapped tiles
    std::vector<Tile*> overlappedTiles;
    for (int y = areaY; y < areaBottom; ++y) {
        for (int x = areaX; x < areaRight; ++x) {
            Tile* existing = m_grid[y * m_width + x];
            if (existing != nullptr && existing != ignoreTile) {
                if (std::find(overlappedTiles.begin(), overlappedTiles.end(), existing) == overlappedTiles.end()) {
                    overlappedTiles.push_back(existing);
                }
            }
        }
    }

    // 2. Delete or trim each overlapped tile
    for (Tile* existing : overlappedTiles) {
        int exX = existing->getPosX();
        int exY = existing->getPosY();
        int exW = existing->getTexWidth();
        int exH = existing->getTexHeight();
        int exRight = exX + exW;
        int exBottom = exY + exH;

        // If the existing tile's origin (top-left) is covered -> Delete completely
        if (exX >= areaX && exX < areaRight && exY >= areaY && exY < areaBottom) {
            deleteTile(existing);
            continue;
        }

        // Clear existing tile's footprint from m_grid
        for (int y = exY; y < exBottom; ++y) {
            for (int x = exX; x < exRight; ++x) {
                if (x >= 0 && x < m_width && y >= 0 && y < m_height &&
                    m_grid[y * m_width + x] == existing) {
                    m_grid[y * m_width + x] = nullptr;
                }
            }
        }

        // Compute remaining rectangular slices around the overlapped area
        int leftW = std::max(0, areaX - exX);
        int rightW = std::max(0, exRight - areaRight);
        int topH = std::max(0, areaY - exY);
        int bottomH = std::max(0, exBottom - areaBottom);

        int areaLeft = leftW * exH;
        int areaRightR = rightW * exH;
        int areaTop = exW * topH;
        int areaBottomR = exW * bottomH;

        int maxArea = std::max({ areaLeft, areaRightR, areaTop, areaBottomR });

        if (maxArea <= 0) {
            deleteTile(existing);
            continue;
        }

        int newX = exX;
        int newY = exY;
        int newW = exW;
        int newH = exH;

        if (maxArea == areaLeft) {
            newW = leftW;
        }
        else if (maxArea == areaRightR) {
            newX = areaRight;
            newW = rightW;
        }
        else if (maxArea == areaTop) {
            newH = topH;
        }
        else {
            newY = areaBottom;
            newH = bottomH;
        }

        existing->setPosX(newX);
        existing->setPosY(newY);
        existing->setTexWidth(newW);
        existing->setTexHeight(newH);

        for (int y = newY; y < newY + newH; ++y) {
            for (int x = newX; x < newX + newW; ++x) {
                m_grid[y * m_width + x] = existing;
            }
        }
    }
}

Tile* TileGrid::placeTile(std::unique_ptr<Tile> tile) {
    if (!tile) return nullptr;

    int startX = tile->getPosX();
    int startY = tile->getPosY();
    int width = tile->getTexWidth();
    int height = tile->getTexHeight();

    // Bounds check
    if (width <= 0 || height <= 0 || startX < 0 || startY < 0 ||
        startX + width > m_width || startY + height > m_height) {
        return nullptr;
    }

    // Carve or delete any overlapped tiles
    resolveOverlaps(startX, startY, width, height);

    // Snap tile transform cleanly to grid coordinates
    tile->setPosX(startX);
    tile->setPosY(startY);
    tile->setTexWidth(width);
    tile->setTexHeight(height);

    Tile* rawTilePtr = tile.get();

    // Save to master container
    m_tiles.push_back(std::move(tile));

    // Map spatial lookup elements
    for (int y = startY; y < startY + height; ++y) {
        for (int x = startX; x < startX + width; ++x) {
            m_grid[y * m_width + x] = rawTilePtr;
        }
    }

    return rawTilePtr;
}

void TileGrid::deleteTile(Tile* tile)
{
    if (!tile) return;

    int startX = tile->getPosX();
    int startY = tile->getPosY();
    int width = tile->getTexWidth();
    int height = tile->getTexHeight();

    for (int y = startY; y < startY + height; ++y) {
        for (int x = startX; x < startX + width; ++x) {
            if (x >= 0 && x < m_width && y >= 0 && y < m_height &&
                m_grid[y * m_width + x] == tile) {
                m_grid[y * m_width + x] = nullptr;
            }
        }
    }

    m_tiles.erase(
        std::remove_if(m_tiles.begin(), m_tiles.end(),
            [tile](const std::unique_ptr<Tile>& ptr) { return ptr.get() == tile; }),
        m_tiles.end()
    );
}

bool TileGrid::setTileTransform(Tile* tile, int x, int y, int width, int height)
{
    if (!tile || width <= 0 || height <= 0 || m_width <= 0 || m_height <= 0) {
        return false;
    }

    // Clamp position inside valid grid range
    int clampedX = std::clamp(x, 0, m_width - 1);
    int clampedY = std::clamp(y, 0, m_height - 1);

    // Clamp dimensions so tile stays within right/bottom boundaries
    int clampedW = std::clamp(width, 1, m_width - clampedX);
    int clampedH = std::clamp(height, 1, m_height - clampedY);

    int oldX = tile->getPosX();
    int oldY = tile->getPosY();
    int oldW = tile->getTexWidth();
    int oldH = tile->getTexHeight();

    // Skip if nothing changed
    if (oldX == clampedX && oldY == clampedY && oldW == clampedW && oldH == clampedH) {
        return true;
    }

    // 1. Clear old footprint from m_grid
    for (int gy = oldY; gy < oldY + oldH; ++gy) {
        for (int gx = oldX; gx < oldX + oldW; ++gx) {
            if (gx >= 0 && gx < m_width && gy >= 0 && gy < m_height &&
                m_grid[gy * m_width + gx] == tile) {
                m_grid[gy * m_width + gx] = nullptr;
            }
        }
    }

    // 2. Carve or delete any tiles overlapped by the new footprint
    resolveOverlaps(clampedX, clampedY, clampedW, clampedH, tile);

    // 3. Update Tile properties
    tile->setPosX(clampedX);
    tile->setPosY(clampedY);
    tile->setTexWidth(clampedW);
    tile->setTexHeight(clampedH);

    // 4. Register new footprint in m_grid
    for (int gy = clampedY; gy < clampedY + clampedH; ++gy) {
        for (int gx = clampedX; gx < clampedX + clampedW; ++gx) {
            m_grid[gy * m_width + gx] = tile;
        }
    }

    return true;
}

bool TileGrid::setTilePosition(Tile* tile, int x, int y)
{
    if (!tile) return false;
    return setTileTransform(tile, x, y, tile->getTexWidth(), tile->getTexHeight());
}

bool TileGrid::setTileSize(Tile* tile, int width, int height)
{
    if (!tile) return false;
    return setTileTransform(tile, tile->getPosX(), tile->getPosY(), width, height);
}

void TileGrid::expandTile(Tile* tile, glm::vec2 to)
{
    if (!tile || m_width <= 0 || m_height <= 0) return;

    int toX = std::clamp(static_cast<int>(std::floor(to.x / TILESIZE)), 0, m_width - 1);
    int toY = std::clamp(static_cast<int>(std::floor(to.y / TILESIZE)), 0, m_height - 1);

    int origX = tile->getPosX();
    int origY = tile->getPosY();
    int origW = tile->getTexWidth();
    int origH = tile->getTexHeight();
    int origRight = origX + origW - 1;
    int origBottom = origY + origH - 1;

    int newX = (toX < origX) ? toX : origX;
    int newY = (toY < origY) ? toY : origY;
    int newRight = (toX < origX) ? origRight : toX;
    int newBottom = (toY < origY) ? origBottom : toY;

    int newW = (newRight - newX) + 1;
    int newH = (newBottom - newY) + 1;

    setTileTransform(tile, newX, newY, newW, newH);
}

void TileGrid::resize(int width, int height)
{
    if (width == m_width && height == m_height) {
        return;
    }

    if (width <= 0 || height <= 0) {
        m_width = 0;
        m_height = 0;
        m_grid.clear();
        m_tiles.clear();
        return;
    }

    m_tiles.erase(
        std::remove_if(m_tiles.begin(), m_tiles.end(),
            [width, height](const std::unique_ptr<Tile>& tile) {
                if (!tile) return true;
                int startX = tile->getPosX();
                int startY = tile->getPosY();
                int tileW = tile->getTexWidth();
                int tileH = tile->getTexHeight();

                return startX < 0 || startY < 0 ||
                    startX + tileW > width || startY + tileH > height;
            }),
        m_tiles.end()
    );

    m_width = width;
    m_height = height;
    m_grid.assign(m_width * m_height, nullptr);

    for (const auto& tile : m_tiles) {
        int startX = tile->getPosX();
        int startY = tile->getPosY();
        int tileW = tile->getTexWidth();
        int tileH = tile->getTexHeight();
        Tile* rawPtr = tile.get();
        for (int y = startY; y < startY + tileH; ++y) {
            for (int x = startX; x < startX + tileW; ++x) {
                m_grid[y * m_width + x] = rawPtr;
            }
        }
    }
}
void TileGrid::clear()
{
    m_tiles.clear();
    std::fill(m_grid.begin(), m_grid.end(), nullptr);
}
Tile* TileGrid::getTile(int x, int y) const
{
    if (x < 0 || x >= m_width || y < 0 || y >= m_height) {
        return nullptr;
    }
    return m_grid[y * m_width + x];
}
Tile* TileGrid::getTile(glm::vec2 worldPos) const {
    return getTile(
        static_cast<int>(std::floor(worldPos.x / TILESIZE)),
        static_cast<int>(std::floor(worldPos.y / TILESIZE))
    );
}
float TileGrid::getWorldWidth() const { return m_width * TILESIZE; }
float TileGrid::getWorldHeight() const { return m_height * TILESIZE; }