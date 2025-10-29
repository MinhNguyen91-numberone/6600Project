// ColorFontStatic.cpp : implementation file
//

#include "stdafx.h"
//#include "T_Battery.h"
#include "ColorFontStatic.h"

#ifdef _DEBUG
#define new DEBUG_NEW
#undef THIS_FILE
static char THIS_FILE[] = __FILE__;
#endif

/////////////////////////////////////////////////////////////////////////////
// CColorFontStatic


CColorFontStatic::CColorFontStatic()
{
	m_crTextColor	=	GetSysColor(COLOR_WINDOWTEXT);
	m_hBackBrush	=	NULL;
	m_hWindowBrush	=	::CreateSolidBrush(GetSysColor(COLOR_3DFACE));
	m_bBold			=	FALSE;
	m_Text=L"";
	m_szFont=L"";
	m_crTextColor= BLACK;
	m_crBkColor= WHITE;
	m_bBold=FALSE;
	m_hBackBrush=NULL;
	m_hWindowBrush=NULL;
	m_lf = {0};
	//CFont		m_font;
}

CColorFontStatic::~CColorFontStatic()
{
	m_font.DeleteObject();
	::DeleteObject(m_hWindowBrush);

	
	if (m_hBackBrush)
	{
		::DeleteObject(m_hBackBrush);
	}
}	


BEGIN_MESSAGE_MAP(CColorFontStatic, CStatic)
	//{{AFX_MSG_MAP(CColorFontStatic)
	ON_WM_PAINT()
	//}}AFX_MSG_MAP
END_MESSAGE_MAP()

/////////////////////////////////////////////////////////////////////////////
// CColorFontStatic message handlers

void CColorFontStatic::PreSubclassWindow() 
{
	// TODO: Add your specialized code here and/or call the base class
	
	CStatic::PreSubclassWindow();
	
	CFont* Font = GetFont();
	if(Font !=NULL)
	{
		Font->GetObject(sizeof(m_lf),&m_lf);
	}
	else
	{
		GetObject(GetStockObject(SYSTEM_FONT),sizeof(m_lf),&m_lf);
	}

	CreateFont();
}

BOOL CColorFontStatic::PreCreateWindow(CREATESTRUCT& cs) 
{
	// TODO: Add your specialized code here and/or call the base class
	
	return CStatic::PreCreateWindow(cs);
}

CColorFontStatic& CColorFontStatic::SetBkColor(COLORREF crBkgnd)
{
	m_crBkColor = crBkgnd;
	
	if (m_hBackBrush)
	{
		::DeleteObject(m_hBackBrush);
	}
	m_hBackBrush = ::CreateSolidBrush(crBkgnd);
	UpdateControl();
	return *this;
}

CColorFontStatic& CColorFontStatic::SetTextColor(COLORREF crTextColor)
{
	m_crTextColor = crTextColor;
	UpdateControl();
	return *this;
}

CColorFontStatic& CColorFontStatic::SetText(CString szText)
{
	if(IsWindow(this->GetSafeHwnd())) 
	{
		SetWindowText(szText);
		UpdateControl();
	}

	return *this;
}

CColorFontStatic& CColorFontStatic::SetFont(LOGFONT lf)
{
	return *this;
}
void CColorFontStatic::CreateFont()
{
	m_font.DeleteObject();
	BOOL bCreated = m_font.CreateFontIndirect(&m_lf);
}

CColorFontStatic& CColorFontStatic::SetFontSize(int nSize)
{

	CFont cf;
	LOGFONT lf;

	cf.CreatePointFont(nSize * 10, m_lf.lfFaceName);
	cf.GetLogFont(&lf);

	m_lf.lfHeight = lf.lfHeight;
	m_lf.lfWidth  = lf.lfWidth;


	CreateFont();
	UpdateControl();

	return *this;
}
void CColorFontStatic::UpdateControl()
{
	CRect (rc);
	GetWindowRect(rc);//取得控制項的範圍
	RedrawWindow();

	GetParent()->ScreenToClient(rc);//將Window Client 的座標轉到控制項
	GetParent()->InvalidateRect(rc,TRUE);
	GetParent()->UpdateWindow();
}

void CColorFontStatic::OnPaint() 
{
	CPaintDC dc(this); // device context for painting
	

	DWORD dwFlags = 0;

	CRect rc;
	GetClientRect(rc);
//	CString szText;
	GetWindowText(m_Text);
	CBitmap bmp;


	CDC* pDCMem;
	CBitmap*	pOldBitmap = NULL;

#if 1
	pDCMem = new CDC;
	pDCMem->CreateCompatibleDC(&dc);
	bmp.CreateCompatibleBitmap(&dc,rc.Width(),rc.Height());
	pOldBitmap = pDCMem->SelectObject(&bmp);
#endif	

#if 0
	
	pDCMem = &dc;
	
#endif

	UINT nMode = pDCMem->SetBkMode(TRANSPARENT);


	COLORREF crText = pDCMem->SetTextColor(m_crTextColor);
	CFont *pOldFont = pDCMem->SelectObject(&m_font);


	// Fill in backgound if not transparent
	CBrush br;
			
	if (m_hBackBrush != NULL)
	{
		br.Attach(m_hBackBrush);
	}
	else
	{
		br.Attach(m_hWindowBrush);
	}				
	
	pDCMem->FillRect(rc,&br);
	br.Detach();
	pDCMem->DrawText(m_Text,rc,dwFlags);
	// Restore DC's State
	pDCMem->SetBkMode(nMode);
	pDCMem->SelectObject(pOldFont);
	pDCMem->SetTextColor(crText);
	
#if 1
	dc.BitBlt(0,0,rc.Width(),rc.Height(),pDCMem,0,0,SRCCOPY);
	// continue DC restore 
	pDCMem->SelectObject ( pOldBitmap ) ;
	delete pDCMem;
#endif
	// TODO: Add your message handler code here
	
	// Do not call CStatic::OnPaint() for painting messages
}


CColorFontStatic& CColorFontStatic::SetFontBold(BOOL bBold)
{	
	
	m_lf.lfWeight = bBold ? FW_BOLD : FW_NORMAL;
	CreateFont();
	UpdateControl();
	return *this;
}

CColorFontStatic& CColorFontStatic::SetBorder(BOOL bSet)
{

	if (!bSet)
		ModifyStyle(WS_BORDER,0,SWP_DRAWFRAME);
	else
		ModifyStyle(0,WS_BORDER,SWP_DRAWFRAME);
		
	return *this;	
}


CColorFontStatic& CColorFontStatic::SetFontType(CString szFont, BYTE byCharSet)
{	
	m_lf.lfCharSet = byCharSet;
	_tcscpy(m_lf.lfFaceName,szFont);
	CreateFont();
	UpdateControl();
	return *this;
}

/////////////////////////////////////////////////////////////////////////////
// CColorFontStatic message handlers
