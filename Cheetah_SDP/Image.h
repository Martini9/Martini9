#ifndef _IMAGE_H_
#define _IMAGE_H_

#define	DISPLAY_COLOR 24

#define MAX_DATA_X			8500
#define MAX_DATA_Y			13000
#define MAX_SINGLE_GLP_DATA	5 * 1024 * 1024

class CImage
{
private:
	typedef struct tagBITMAPINFO_NEW {
		BITMAPINFOHEADER    bmiHeader;
		RGBQUAD             bmiColors[256];
	} BITMAPINFO_NEW, FAR* LPBITMAPINFO_NEW, * PBITMAPINFO_NEW;

	int		m_DispMaxX;
	int		m_DispMaxY;
	BOOL	m_bMakeMemory;
	RECT	m_ReSizeRect;

	// Bit Error Display
	int		m_pBitErrorX[MAX_DATA_X * MAX_DATA_Y];
	int		m_pBitErrorY[MAX_DATA_X * MAX_DATA_Y];
	int		m_nBitErrorCount;
	int		m_nDisplayPixelCount;
	int		m_nCircle_Radius;

	void	DrawStatus(HDC hdc, int posX, int posY, int istatus);

public:
	CImage();
	~CImage();
	char	m_strDisplayMessage[64];
	char	m_strDisplayMessage2[64];
	BOOL	SaveImageToFile(HWND hDlg, HBITMAP hbit, int sizeX, int sizeY);

	void	RawToBmp(int iMode, BYTE* pRawBuffer, BYTE* pBmpBuffer, int size_x, int size_y);
	void	bit10_To_bit8(BYTE* pSrcBuffer, BYTE* pDestBuffer, unsigned int nWidth, unsigned int nHeight);
	void	bit12_To_bit8(BYTE* pSrcBuffer, BYTE* pDestBuffer, unsigned int nWidth, unsigned int nHeight);
	void	Make8BitFunction(BYTE* pImage, BYTE* pDest, unsigned int nWidth, unsigned int nHeight);
	void	Make10BitFunction(BYTE* pImage, BYTE* pDest, unsigned int nWidth, unsigned int nHeight);
	void	Make12BitFunction(BYTE* pImage, BYTE* pDest, unsigned int nWidth, unsigned int nHeight);

	void	DisplayImage(HWND hwnd, HDC hDC, BYTE* pBmpBuffer, int ImageSizeX, int ImageSizeY);
	BOOL	GetBitErrorCount(DWORD dwCount, int nXsize, LPBYTE pDataBuffer, LPBYTE pPtnBuffer);
	RECT	rect;
};
extern CImage gClsImage;

#endif /* _IMAGE_H_ */