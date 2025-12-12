<Global.Microsoft.VisualBasic.CompilerServices.DesignerGenerated()> _
Partial Public Class caculater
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

    '注意: 以下為 Windows Form 設計工具所需的程序
    '可以使用 Windows Form 設計工具進行修改。
    '請不要使用程式碼編輯器進行修改。
    <System.Diagnostics.DebuggerStepThrough()> _
    Private Sub InitializeComponent()
        Me.mainMenu1 = New System.Windows.Forms.MainMenu
        Me.caculbback = New System.Windows.Forms.Label
        Me.cacubuttclr = New System.Windows.Forms.Button
        Me.cacubutt1 = New System.Windows.Forms.Button
        Me.cacubutt2 = New System.Windows.Forms.Button
        Me.cacubutt3 = New System.Windows.Forms.Button
        Me.cacubutt4 = New System.Windows.Forms.Button
        Me.cacubutt8 = New System.Windows.Forms.Button
        Me.cacubutt7 = New System.Windows.Forms.Button
        Me.cacubutt6 = New System.Windows.Forms.Button
        Me.cacubutt5 = New System.Windows.Forms.Button
        Me.cacubuttexit = New System.Windows.Forms.Button
        Me.cacubuttyes = New System.Windows.Forms.Button
        Me.caculbrange = New System.Windows.Forms.Label
        Me.cacubutt10 = New System.Windows.Forms.Button
        Me.cacubutt9 = New System.Windows.Forms.Button
        Me.SuspendLayout()
        '
        'caculbback
        '
        Me.caculbback.BackColor = System.Drawing.SystemColors.ControlLightLight
        Me.caculbback.Font = New System.Drawing.Font("標楷體", 14.0!, System.Drawing.FontStyle.Regular)
        Me.caculbback.Location = New System.Drawing.Point(241, 10)
        Me.caculbback.Name = "caculbback"
        Me.caculbback.Size = New System.Drawing.Size(146, 25)
        Me.caculbback.Text = "0"
        Me.caculbback.TextAlign = System.Drawing.ContentAlignment.TopRight
        '
        'cacubuttclr
        '
        Me.cacubuttclr.BackColor = System.Drawing.Color.LightGreen
        Me.cacubuttclr.Font = New System.Drawing.Font("標楷體", 14.0!, System.Drawing.FontStyle.Regular)
        Me.cacubuttclr.ForeColor = System.Drawing.Color.DarkBlue
        Me.cacubuttclr.Location = New System.Drawing.Point(165, 109)
        Me.cacubuttclr.Name = "cacubuttclr"
        Me.cacubuttclr.Size = New System.Drawing.Size(70, 25)
        Me.cacubuttclr.TabIndex = 1
        Me.cacubuttclr.Text = "清除"
        '
        'cacubutt1
        '
        Me.cacubutt1.BackColor = System.Drawing.Color.LightGreen
        Me.cacubutt1.Font = New System.Drawing.Font("標楷體", 14.0!, System.Drawing.FontStyle.Regular)
        Me.cacubutt1.ForeColor = System.Drawing.Color.DarkBlue
        Me.cacubutt1.Location = New System.Drawing.Point(89, 47)
        Me.cacubutt1.Name = "cacubutt1"
        Me.cacubutt1.Size = New System.Drawing.Size(70, 25)
        Me.cacubutt1.TabIndex = 2
        Me.cacubutt1.Text = "+1000"
        '
        'cacubutt2
        '
        Me.cacubutt2.BackColor = System.Drawing.Color.LightGreen
        Me.cacubutt2.Font = New System.Drawing.Font("標楷體", 14.0!, System.Drawing.FontStyle.Regular)
        Me.cacubutt2.ForeColor = System.Drawing.Color.DarkBlue
        Me.cacubutt2.Location = New System.Drawing.Point(165, 47)
        Me.cacubutt2.Name = "cacubutt2"
        Me.cacubutt2.Size = New System.Drawing.Size(70, 25)
        Me.cacubutt2.TabIndex = 3
        Me.cacubutt2.Text = "+100"
        '
        'cacubutt3
        '
        Me.cacubutt3.BackColor = System.Drawing.Color.LightGreen
        Me.cacubutt3.Font = New System.Drawing.Font("標楷體", 14.0!, System.Drawing.FontStyle.Regular)
        Me.cacubutt3.ForeColor = System.Drawing.Color.DarkBlue
        Me.cacubutt3.Location = New System.Drawing.Point(241, 47)
        Me.cacubutt3.Name = "cacubutt3"
        Me.cacubutt3.Size = New System.Drawing.Size(70, 25)
        Me.cacubutt3.TabIndex = 4
        Me.cacubutt3.Text = "+10"
        '
        'cacubutt4
        '
        Me.cacubutt4.BackColor = System.Drawing.Color.LightGreen
        Me.cacubutt4.Font = New System.Drawing.Font("標楷體", 14.0!, System.Drawing.FontStyle.Regular)
        Me.cacubutt4.ForeColor = System.Drawing.Color.DarkBlue
        Me.cacubutt4.Location = New System.Drawing.Point(317, 47)
        Me.cacubutt4.Name = "cacubutt4"
        Me.cacubutt4.Size = New System.Drawing.Size(70, 25)
        Me.cacubutt4.TabIndex = 5
        Me.cacubutt4.Text = "+1"
        '
        'cacubutt8
        '
        Me.cacubutt8.BackColor = System.Drawing.Color.LightGreen
        Me.cacubutt8.Font = New System.Drawing.Font("標楷體", 14.0!, System.Drawing.FontStyle.Regular)
        Me.cacubutt8.ForeColor = System.Drawing.Color.DarkBlue
        Me.cacubutt8.Location = New System.Drawing.Point(317, 78)
        Me.cacubutt8.Name = "cacubutt8"
        Me.cacubutt8.Size = New System.Drawing.Size(70, 25)
        Me.cacubutt8.TabIndex = 6
        Me.cacubutt8.Text = "-1"
        '
        'cacubutt7
        '
        Me.cacubutt7.BackColor = System.Drawing.Color.LightGreen
        Me.cacubutt7.Font = New System.Drawing.Font("標楷體", 14.0!, System.Drawing.FontStyle.Regular)
        Me.cacubutt7.ForeColor = System.Drawing.Color.DarkBlue
        Me.cacubutt7.Location = New System.Drawing.Point(241, 78)
        Me.cacubutt7.Name = "cacubutt7"
        Me.cacubutt7.Size = New System.Drawing.Size(70, 25)
        Me.cacubutt7.TabIndex = 7
        Me.cacubutt7.Text = "-10"
        '
        'cacubutt6
        '
        Me.cacubutt6.BackColor = System.Drawing.Color.LightGreen
        Me.cacubutt6.Font = New System.Drawing.Font("標楷體", 14.0!, System.Drawing.FontStyle.Regular)
        Me.cacubutt6.ForeColor = System.Drawing.Color.DarkBlue
        Me.cacubutt6.Location = New System.Drawing.Point(165, 78)
        Me.cacubutt6.Name = "cacubutt6"
        Me.cacubutt6.Size = New System.Drawing.Size(70, 25)
        Me.cacubutt6.TabIndex = 8
        Me.cacubutt6.Text = "-100"
        '
        'cacubutt5
        '
        Me.cacubutt5.BackColor = System.Drawing.Color.LightGreen
        Me.cacubutt5.Font = New System.Drawing.Font("標楷體", 14.0!, System.Drawing.FontStyle.Regular)
        Me.cacubutt5.ForeColor = System.Drawing.Color.DarkBlue
        Me.cacubutt5.Location = New System.Drawing.Point(89, 78)
        Me.cacubutt5.Name = "cacubutt5"
        Me.cacubutt5.Size = New System.Drawing.Size(70, 25)
        Me.cacubutt5.TabIndex = 9
        Me.cacubutt5.Text = "-1000"
        '
        'cacubuttexit
        '
        Me.cacubuttexit.BackColor = System.Drawing.Color.LightGreen
        Me.cacubuttexit.Font = New System.Drawing.Font("標楷體", 14.0!, System.Drawing.FontStyle.Regular)
        Me.cacubuttexit.ForeColor = System.Drawing.Color.DarkBlue
        Me.cacubuttexit.Location = New System.Drawing.Point(317, 109)
        Me.cacubuttexit.Name = "cacubuttexit"
        Me.cacubuttexit.Size = New System.Drawing.Size(70, 25)
        Me.cacubuttexit.TabIndex = 10
        Me.cacubuttexit.Text = "離開"
        '
        'cacubuttyes
        '
        Me.cacubuttyes.BackColor = System.Drawing.Color.LightGreen
        Me.cacubuttyes.Font = New System.Drawing.Font("標楷體", 14.0!, System.Drawing.FontStyle.Regular)
        Me.cacubuttyes.ForeColor = System.Drawing.Color.DarkBlue
        Me.cacubuttyes.Location = New System.Drawing.Point(241, 109)
        Me.cacubuttyes.Name = "cacubuttyes"
        Me.cacubuttyes.Size = New System.Drawing.Size(70, 25)
        Me.cacubuttyes.TabIndex = 11
        Me.cacubuttyes.Text = "確定"
        '
        'caculbrange
        '
        Me.caculbrange.BackColor = System.Drawing.Color.LightSteelBlue
        Me.caculbrange.Font = New System.Drawing.Font("標楷體", 14.0!, System.Drawing.FontStyle.Regular)
        Me.caculbrange.ForeColor = System.Drawing.Color.Black
        Me.caculbrange.Location = New System.Drawing.Point(13, 10)
        Me.caculbrange.Name = "caculbrange"
        Me.caculbrange.Size = New System.Drawing.Size(222, 25)
        Me.caculbrange.Text = "0 ~ 0"
        Me.caculbrange.TextAlign = System.Drawing.ContentAlignment.TopCenter
        '
        'cacubutt10
        '
        Me.cacubutt10.BackColor = System.Drawing.Color.LightGreen
        Me.cacubutt10.Font = New System.Drawing.Font("標楷體", 14.0!, System.Drawing.FontStyle.Regular)
        Me.cacubutt10.ForeColor = System.Drawing.Color.DarkBlue
        Me.cacubutt10.Location = New System.Drawing.Point(13, 78)
        Me.cacubutt10.Name = "cacubutt10"
        Me.cacubutt10.Size = New System.Drawing.Size(70, 25)
        Me.cacubutt10.TabIndex = 14
        Me.cacubutt10.Text = "-10000"
        '
        'cacubutt9
        '
        Me.cacubutt9.BackColor = System.Drawing.Color.LightGreen
        Me.cacubutt9.Font = New System.Drawing.Font("標楷體", 14.0!, System.Drawing.FontStyle.Regular)
        Me.cacubutt9.ForeColor = System.Drawing.Color.DarkBlue
        Me.cacubutt9.Location = New System.Drawing.Point(13, 47)
        Me.cacubutt9.Name = "cacubutt9"
        Me.cacubutt9.Size = New System.Drawing.Size(70, 25)
        Me.cacubutt9.TabIndex = 13
        Me.cacubutt9.Text = "+10000"
        '
        'caculater
        '
        Me.AutoScaleDimensions = New System.Drawing.SizeF(96.0!, 96.0!)
        Me.AutoScaleMode = System.Windows.Forms.AutoScaleMode.Dpi
        Me.BackColor = System.Drawing.Color.LightSteelBlue
        Me.ClientSize = New System.Drawing.Size(403, 143)
        Me.Controls.Add(Me.cacubutt10)
        Me.Controls.Add(Me.cacubutt9)
        Me.Controls.Add(Me.caculbrange)
        Me.Controls.Add(Me.cacubuttyes)
        Me.Controls.Add(Me.cacubuttexit)
        Me.Controls.Add(Me.cacubutt5)
        Me.Controls.Add(Me.cacubutt6)
        Me.Controls.Add(Me.cacubutt7)
        Me.Controls.Add(Me.cacubutt8)
        Me.Controls.Add(Me.cacubutt4)
        Me.Controls.Add(Me.cacubutt3)
        Me.Controls.Add(Me.cacubutt2)
        Me.Controls.Add(Me.cacubutt1)
        Me.Controls.Add(Me.cacubuttclr)
        Me.Controls.Add(Me.caculbback)
        Me.MaximizeBox = False
        Me.Name = "caculater"
        Me.Text = "caculater"
        Me.ResumeLayout(False)

    End Sub
    Friend WithEvents caculbback As System.Windows.Forms.Label
    Friend WithEvents cacubuttclr As System.Windows.Forms.Button
    Friend WithEvents cacubutt1 As System.Windows.Forms.Button
    Friend WithEvents cacubutt2 As System.Windows.Forms.Button
    Friend WithEvents cacubutt3 As System.Windows.Forms.Button
    Friend WithEvents cacubutt4 As System.Windows.Forms.Button
    Friend WithEvents cacubutt8 As System.Windows.Forms.Button
    Friend WithEvents cacubutt7 As System.Windows.Forms.Button
    Friend WithEvents cacubutt6 As System.Windows.Forms.Button
    Friend WithEvents cacubutt5 As System.Windows.Forms.Button
    Friend WithEvents cacubuttexit As System.Windows.Forms.Button
    Friend WithEvents cacubuttyes As System.Windows.Forms.Button
    Friend WithEvents caculbrange As System.Windows.Forms.Label
    Friend WithEvents cacubutt10 As System.Windows.Forms.Button
    Friend WithEvents cacubutt9 As System.Windows.Forms.Button
    Public WithEvents mainMenu1 As System.Windows.Forms.MainMenu
End Class
