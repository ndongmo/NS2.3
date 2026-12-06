/*!
* \file TileSheet.h
* \brief Simple Tile Sheet class.
* \author Ndongmo Silatsa Fabrice
* \date 27-10-2016
* \version 1.1
*/

#pragma once

#include "CoreTypes.h"
#include <cmath>
#include <glm/glm.hpp>

namespace NS2
{
	class TileSheet
	{
	public:
		void init(GLTexture* texture, ColorRGBA8 color, glm::ivec2 dims, bool invX, bool invY, GLubyte depth)
		{
			this->texture = texture;
			this->color = color;
			this->dims = dims;
			this->depth = depth;
			this->index = 0;
			this->invX = invX;
			this->invY = invY;
			this->uvRect = { 0.0f, 0.0f, 1.0f, 1.0f };
			updateUV();
		}

		void updateUV()
		{
			const float ox = invX ? 1.0f : 0.0f;
			const float oy = invY ? 1.0f : 0.0f;
			const float sx = invX ? -1.0f : 1.0f;
			const float sy = invY ? -1.0f : 1.0f;

			if (dims.x * dims.y > 1) {
				int xTile = index % dims.x;
				int yTile = index / dims.x;

				uvRect.x = (xTile + ox) / static_cast<float>(dims.x);
				uvRect.y = (yTile + oy) / static_cast<float>(dims.y);
				uvRect.z = sx / static_cast<float>(dims.x);
				uvRect.w = sy / static_cast<float>(dims.y);
			}
			else {
				uvRect.x = ox;
				uvRect.y = oy;
				uvRect.z = std::abs(uvRect.z) * sx;
				uvRect.w = std::abs(uvRect.w) * sy;
			}
		}

		void inverseX(bool inv)
		{
			if (invX != inv) {
				invX = inv;
				updateUV();
			}
		}

		void inverseY(bool inv)
		{
			if (invY != inv) {
				invY = inv;
				updateUV();
			}
		}

		void setIndex(unsigned int index)
		{
			this->index = index;
			updateUV();
		}

		void setDims(int x, int y)
		{
			dims = { x, y };
			index = 0;
			uvRect.z = uvRect.w = 1.0f;
			updateUV();
		}

		void setUvRect(float w, float h)
		{
			if (w != 0.0f && h != 0.0f) {
				uvRect.z = w;
				uvRect.w = h;
				updateUV();
			}
		}

		void setUvRectW(float w)
		{
			if (w != 0.0f) {
				uvRect.z = w;
				updateUV();
			}
		}

		void setUvRectH(float h)
		{
			if (h != 0.0f) {
				uvRect.w = h;
				updateUV();
			}
		}

		bool getInvX() const { return invX; }
		bool getInvY() const { return invY; }
		int getDimsX() const { return dims.x; }
		int getDimsY() const { return dims.y; }
		int getDim() const { return dims.x * dims.y; }
		glm::ivec2 getDims() const { return dims; }
		unsigned int getIndex() const { return index; }
		const glm::vec4& getUvRect() const { return uvRect; }

		GLTexture* texture = nullptr;	/* Tile texture */
		ColorRGBA8 color;				/* Part color */
		GLubyte depth = 0;				/* Texture depth */

	private:
		glm::vec4 uvRect = glm::vec4(0.0f, 0.0f, 1.0f, 1.0f);	/* UV data */
		glm::ivec2 dims = glm::ivec2(1, 1);						/* Tile dimensions */
		unsigned int index = 0;									/* Current tile index */
		bool invX = false;										/* Flip X axis */
		bool invY = false;										/* Flip Y axis */
	};
}
