#if !defined(AFX_COLORFONTSTATIC_H__2403B224_20DC_47CA_8976_367B9E09A7FD__INCLUDED_)
#define AFX_COLORFONTSTATIC_H__2403B224_20DC_47CA_8976_367B9E09A7FD__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000
// ColorFontStatic.h : header file
//
/////////////////////////////////////////////////////////////////////////////
// CColorFontStatic window
#define RED			RGB(127,  0,  0)
#define GREEN		RGB(  0,127,  0)
#define BLUE		RGB(  0,  0,127)
#define LIGHTRED	RGB(255,  0,  0)
#define LIGHTGREEN	RGB(  0,255,  0)
#define LIGHTBLUE	RGB(  0,  0,255)
#define BLACK		RGB(  0,  0,  0)
#define WHITE		RGB(255,255,255)
#define GRAY		RGB(192,192,192)
#define YELLOW		RGB(127,127,0)
#define DARKYELLOW	RGB(255,255,0)
#define MAGENTA		RGB(255,0,255)
#define CYAN		RGB(0,255,255)
#define DARKCYAN	RGB(0,127,127)
#define DARKGRAY	RGB(128,128,128)

class CColorFontStatic : public CStatic
{
	// Construction
public:
	CColorFontStatic();

	// Attributes
public:

	// Operations
public:
	virtual CColorFontStatic& SetBkColor(COLORREF crBkgnd);
	virtual CColorFontStatic& SetTextColor(COLORREF crTextColor);
	virtual CColorFontStatic& SetText(CString szText);
	virtual CColorFontStatic& SetFontBold(BOOL bBold);
	virtual CColorFontStatic& SetFontType(CString szFont, BYTE byCharSet = ANSI_CHARSET);
	virtual CColorFontStatic& SetFontSize(int nSize);
	virtual CColorFontStatic& SetFont(LOGFONT lf);
	virtual	CColorFontStatic& SetBorder(BOOL bSet);


	// Overrides
	// ClassWizard generated virtual function overrides
	//{{AFX_VIRTUAL(CColorFontStatic)
protected:
	virtual void PreSubclassWindow();
	virtual BOOL PreCreateWindow(CREATESTRUCT& cs);
	//}}AFX_VIRTUAL

	// Implementation
public:
	virtual ~CColorFontStatic();

	// Generated message map functions
protected:
	//{{AFX_MSG(CColorFontStatic)
	afx_msg void OnPaint();
	//}}AFX_MSG
	void UpdateControl();
	void CreateFont();
	CString		m_Text;
	CString		m_szFont;
	COLORREF	m_crTextColor;
	COLORREF	m_crBkColor;
	BOOL		m_bBold;
	HBRUSH		m_hBackBrush;
	HBRUSH		m_hWindowBrush;
	LOGFONT		m_lf;
	CFont		m_font;
	DECLARE_MESSAGE_MAP()
};

/////////////////////////////////////////////////////////////////////////////

//{{AFX_INSERT_LOCATION}}
// Microsoft Visual C++ will insert additional declarations immediately before the previous line.

#endif // !defined(AFX_COLORFONTSTATIC_H__2403B224_20DC_47CA_8976_367B9E09A7FD__INCLUDED_)
