object Form5: TForm5
  Left = 398
  Top = 553
  BorderStyle = bsDialog
  Caption = 'SET IO MODE'
  ClientHeight = 124
  ClientWidth = 414
  Color = clBtnFace
  Font.Charset = DEFAULT_CHARSET
  Font.Color = clWindowText
  Font.Height = -11
  Font.Name = 'MS Sans Serif'
  Font.Style = []
  OldCreateOrder = False
  PixelsPerInch = 96
  TextHeight = 13
  object Button1: TButton
    Left = 56
    Top = 48
    Width = 65
    Height = 33
    Caption = 'NORMAL'
    TabOrder = 0
    OnClick = Button1Click
  end
  object Button2: TButton
    Left = 136
    Top = 48
    Width = 65
    Height = 33
    Caption = 'ON'
    TabOrder = 1
    OnClick = Button2Click
  end
  object Button3: TButton
    Left = 216
    Top = 48
    Width = 65
    Height = 33
    Caption = 'OFF'
    TabOrder = 2
    OnClick = Button3Click
  end
  object Button4: TButton
    Left = 296
    Top = 48
    Width = 65
    Height = 33
    Caption = 'XOR'
    TabOrder = 3
    OnClick = Button4Click
  end
end
