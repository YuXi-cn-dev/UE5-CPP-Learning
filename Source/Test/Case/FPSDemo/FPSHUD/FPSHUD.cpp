// Fill out your copyright notice in the Description page of Project Settings.


#include "FPSHUD.h"
#include "Engine/Texture2D.h"
#include "Engine/Canvas.h"
#include "RenderResource.h"

void AFPSHUD::DrawHUD()
{
	Super::DrawHUD();

	if (CrosshairTexture)
	{
		// 1. 获取屏幕正中心的坐标
		FVector2D Center(Canvas->ClipX * 0.5f, Canvas->ClipY * 0.5f);

		// 2. 计算绘制起点: 屏幕中心减去准星宽高的一半，实现绝对居中
		FVector2D CrosshairDrawPosition(Center.X - (CrosshairTexture->GetSurfaceWidth() * 0.5f), Center.Y - (CrosshairTexture->GetSurfaceHeight() * 0.5));

		// 3. 创建绘制图块（位置、纹理资源、颜色）
		FCanvasTileItem TileItem(CrosshairDrawPosition, CrosshairTexture->GetResource(), FLinearColor::White);

		// 4. 设置混合模式为半透明，以显示准星的 Alpha 通道
		TileItem.BlendMode = SE_BLEND_AlphaBlend;

		// 5. 将准星绘制到画布（屏幕）上
		Canvas->DrawItem(TileItem);
	}
}