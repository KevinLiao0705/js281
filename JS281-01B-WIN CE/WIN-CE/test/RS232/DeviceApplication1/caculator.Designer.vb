<Global.Microsoft.VisualBasic.CompilerServices.DesignerGenerated()> _
Partial Public Class caculator
    Inherits System.Windows.Forms.Form

    'Form 覆寫 Dispose 以清除元件清單。
    <System.Diagnostics.DebuggerNonUserCode()> _
    Protected Overrides Sub Dispose(ByVal disposing As Boolean)
        If disposing AndAlso components IsNot Nothing Then
            components.Dispose()
        End If
        MyBase.Dispose(disposing)
    End Sub

    '為 Windows Form 設計工具的必要項
    Private components As System.ComponentModel.IContainer
    Private mainMenu1 As System.Windows.Forms.MainMenu

    '注意: 以下為 Windows Form 設計工具所需的程序
    '可以使用 Windows Form 設計工具進行修改。
    '請不要使用程式碼編輯器進行修改。
    <System.Diagnostics.DebuggerStepThrough()> _
    Private Sub InitializeComponent()
        Me.mainMenu1 = New System.Windows.Forms.MainMenu
        Me.Button5 = New System.Windows.Forms.Button
        Me.Button1 = New System.Windows.Forms.Button
        Me.Button2 = New System.Windows.Forms.Button
        Me.Button6 = New System.Windows.Forms.Button
        Me.Button3 = New System.Windows.Forms.Button
        Me.Button7 = New System.Windows.Forms.Button
        Me.Button4 = New System.Windows.Forms.Button
        Me.Button8 = New System.Windows.Forms.Button
        Me.txtback = New System.Windows.Forms.TextBox
        Me.butclear = New System.Windows.Forms.Button
        Me.butcacuexit = New System.Windows.Forms.Button
        Me.SuspendLayout()
        '
        'Button5
        '
        Me.Button5.Location = New System.Drawing.Point(45, 163)
        Me.Button5.Name = "Button5"
        Me.Button5.Size = New System.Drawing.Size(63, 44)
        Me.Button5.TabIndex = 3
        Me.Button5.Text = "-1000"
        '
        'Button1
        '
        Me.Button1.Location = New System.Drawing.Point(45, 103)
        Me.Button1.Name = "Button1"
        Me.Button1.Size = New System.Drawing.Size(63, 44)
        Me.Button1.TabIndex = 4
        Me.Button1.Text = "+1000"
        '
        'Button2
        '
        Me.Button2.Location = New System.Drawing.Point(127, 103)
        Me.Button2.Name = "Button2"
        Me.Button2.Size = New System.Drawing.Size(63, 44)
        Me.Button2.TabIndex = 5
        Me.Button2.Text = "+100"
        '
        'Button6
        '
        Me.Button6.Location = New System.Drawing.Point(127, 163)
        Me.Button6.Name = "Button6"
        Me.Button6.Size = New System.Drawing.Size(63, 44)
        Me.Button6.TabIndex = 6
        Me.Button6.Text = "-100"
        '
        'Button3
        '
        Me.Button3.Location = New System.Drawing.Point(207, 103)
        Me.Button3.Name = "Button3"
        Me.Button3.Size = New System.Drawing.Size(63, 44)
        Me.Button3.TabIndex = 7
        Me.Button3.Text = "+10"
        '
        'Button7
        '
        Me.Button7.Location = New System.Drawing.Point(207, 163)
        Me.Button7.Name = "Button7"
        Me.Button7.Size = New System.Drawing.Size(63, 44)
        Me.Button7.TabIndex = 8
        Me.Button7.Text = "-10"
        '
        'Button4
        '
        Me.Button4.Location = New System.Drawing.Point(287, 103)
        Me.Button4.Name = "Button4"
        Me.Button4.Size = New System.Drawing.Size(63, 44)
        Me.Button4.TabIndex = 9
        Me.Button4.Text = "+1"
        '
        'Button8
        '
        Me.Button8.Location = New System.Drawing.Point(287, 163)
        Me.Button8.Name = "Button8"
        Me.Button8.Size = New System.Drawing.Size(63, 44)
        Me.Button8.TabIndex = 10
        Me.Button8.Text = "-1"
        '
        'txtback
        '
        Me.txtback.Location = New System.Drawing.Point(56, 56)
        Me.txtback.Name = "txtback"
        Me.txtback.Size = New System.Drawing.Size(121, 23)
        Me.txtback.TabIndex = 11
        Me.txtback.Text = "0"
        '
        'butclear
        '
        Me.butclear.Location = New System.Drawing.Point(207, 44)
        Me.butclear.Name = "butclear"
        Me.butclear.Size = New System.Drawing.Size(63, 44)
        Me.butclear.TabIndex = 12
        Me.butclear.Text = "Clear"
        '
        'butcacuexit
        '
        Me.butcacuexit.Location = New System.Drawing.Point(287, 44)
        Me.butcacuexit.Name = "butcacuexit"
        Me.butcacuexit.Size = New System.Drawing.Size(63, 44)
        Me.butcacuexit.TabIndex = 13
        Me.butcacuexit.Text = "Exit"
        '
        'caculator
        '
        Me.AutoScaleDimensions = New System.Drawing.SizeF(96.0!, 96.0!)
        Me.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Dpi
        Me.AutoScroll = True
        Me.ClientSize = New System.Drawing.Size(398, 255)
        Me.ControlBox = False
        Me.Controls.Add(Me.butcacuexit)
        Me.Controls.Add(Me.butclear)
        Me.Controls.Add(Me.txtback)
        Me.Controls.Add(Me.Button8)
        Me.Controls.Add(Me.Button4)
        Me.Controls.Add(Me.Button7)
        Me.Controls.Add(Me.Button3)
        Me.Controls.Add(Me.Button6)
        Me.Controls.Add(Me.Button2)
        Me.Controls.Add(Me.Button1)
        Me.Controls.Add(Me.Button5)
        Me.Location = New System.Drawing.Point(120, 100)
        Me.MaximizeBox = False
        Me.Menu = Me.mainMenu1
        Me.MinimizeBox = False
        Me.Name = "caculator"
        Me.Text = "輸入數字"
        Me.TopMost = True
        Me.ResumeLayout(False)

    End Sub
    Friend WithEvents Button5 As System.Windows.Forms.Button
    Friend WithEvents Button1 As System.Windows.Forms.Button
    Friend WithEvents Button2 As System.Windows.Forms.Button
    Friend WithEvents Button6 As System.Windows.Forms.Button
    Friend WithEvents Button3 As System.Windows.Forms.Button
    Friend WithEvents Button7 As System.Windows.Forms.Button
    Friend WithEvents Button4 As System.Windows.Forms.Button
    Friend WithEvents Button8 As System.Windows.Forms.Button
    Friend WithEvents txtback As System.Windows.Forms.TextBox
    Friend WithEvents butclear As System.Windows.Forms.Button
    Friend WithEvents butcacuexit As System.Windows.Forms.Button
End Class
