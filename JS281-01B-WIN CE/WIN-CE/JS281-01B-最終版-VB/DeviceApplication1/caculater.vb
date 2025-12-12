Public Class caculater

    Private Sub caculater_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load

        Call caculaterscreen()

        Me.TopMost = True
        caculbback.ForeColor = Color.DodgerBlue
        caculbback.Text = caculbr
        caculbrange.Text = caculbll & " ~ " & caculblr
        caculbr1 = 0
    End Sub

    Private Sub cacubutt1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt1.Click
        caculbr1 = caculbr1 * 10 + 1
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubutt2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt2.Click
        caculbr1 = caculbr1 * 10 + 2
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubutt3_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt3.Click
        caculbr1 = caculbr1 * 10 + 3
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubutt4_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt4.Click
        caculbr1 = caculbr1 * 10 + 4
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubutt5_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt5.Click
        caculbr1 = caculbr1 * 10 + 5
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubutt6_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt6.Click
        caculbr1 = caculbr1 * 10 + 6
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubutt7_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt7.Click
        caculbr1 = caculbr1 * 10 + 7
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubutt8_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt8.Click
        caculbr1 = caculbr1 * 10 + 8
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubuttclr_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubuttclr.Click
        caculbback.Text = 0
        caculbr1 = 0
    End Sub

    Private Sub cacubuttyes_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubuttyes.Click
        cacutest = caculbback.Text
        If cacutest >= caculbll And cacutest <= caculblr Then
            Me.TopMost = False
            Me.Close()
            caculbr = caculbback.Text
        Else
            caculbback.Text = caculbr
            caculbr1 = 0
            caculbback.ForeColor = Color.DodgerBlue
        End If
    End Sub

    Private Sub cacubutt9_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt9.Click
        caculbr1 = caculbr1 * 10 + 9
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Private Sub cacubutt10_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles cacubutt10.Click
        caculbr1 = caculbr1 * 10 + 0
        caculbback.Text = caculbr1
        caculbback.ForeColor = Color.Black
    End Sub

    Public Sub caculaterscreen()
        Me.Top = 80 * y_screen
        Me.Left = 130 * x_screen

        Me.Width = Me.Width * x_screen
        Me.Height = Me.Height * y_screen

        'caculater-------------------------------------------------------------------------------------------------------------------
        'Label16
        Me.caculbrange.Width = Me.caculbrange.Width * x_screen
        Me.caculbrange.Height = Me.caculbrange.Height * y_screen
        Me.caculbrange.Location = New Point(15 * x_screen, 33 * y_screen)
        Me.caculbrange.Font = New Font("標楷體", 16 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'caculbback
        Me.caculbback.Width = Me.caculbback.Width * x_screen
        Me.caculbback.Height = Me.caculbback.Height * y_screen
        Me.caculbback.Location = New Point(183 * x_screen, 33 * y_screen)
        Me.caculbback.Font = New Font("標楷體", 16 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'cacubutt7
        Me.cacubutt7.Width = Me.cacubutt7.Width * x_screen
        Me.cacubutt7.Height = Me.cacubutt7.Height * y_screen
        Me.cacubutt7.Location = New Point(39 * x_screen, 71 * y_screen)
        Me.cacubutt7.Font = New Font("標楷體", 16 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'cacubutt8
        Me.cacubutt8.Width = Me.cacubutt8.Width * x_screen
        Me.cacubutt8.Height = Me.cacubutt8.Height * y_screen
        Me.cacubutt8.Location = New Point(118 * x_screen, 71 * y_screen)
        Me.cacubutt8.Font = New Font("標楷體", 16 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'cacubutt9
        Me.cacubutt9.Width = Me.cacubutt9.Width * x_screen
        Me.cacubutt9.Height = Me.cacubutt9.Height * y_screen
        Me.cacubutt9.Location = New Point(199 * x_screen, 71 * y_screen)
        Me.cacubutt9.Font = New Font("標楷體", 16 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'cacubutt10
        Me.cacubutt10.Width = Me.cacubutt10.Width * x_screen
        Me.cacubutt10.Height = Me.cacubutt10.Height * y_screen
        Me.cacubutt10.Location = New Point(281 * x_screen, 71 * y_screen)
        Me.cacubutt10.Font = New Font("標楷體", 16 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'cacubutt4
        Me.cacubutt4.Width = Me.cacubutt4.Width * x_screen
        Me.cacubutt4.Height = Me.cacubutt4.Height * y_screen
        Me.cacubutt4.Location = New Point(39 * x_screen, 149 * y_screen)
        Me.cacubutt4.Font = New Font("標楷體", 16 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'cacubutt5
        Me.cacubutt5.Width = Me.cacubutt5.Width * x_screen
        Me.cacubutt5.Height = Me.cacubutt5.Height * y_screen
        Me.cacubutt5.Location = New Point(118 * x_screen, 149 * y_screen)
        Me.cacubutt5.Font = New Font("標楷體", 16 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'cacubutt6
        Me.cacubutt6.Width = Me.cacubutt6.Width * x_screen
        Me.cacubutt6.Height = Me.cacubutt6.Height * y_screen
        Me.cacubutt6.Location = New Point(199 * x_screen, 149 * y_screen)
        Me.cacubutt6.Font = New Font("標楷體", 16 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'cacubuttclr
        Me.cacubuttclr.Width = Me.cacubuttclr.Width * x_screen
        Me.cacubuttclr.Height = Me.cacubuttclr.Height * y_screen
        Me.cacubuttclr.Location = New Point(281 * x_screen, 149 * y_screen)
        Me.cacubuttclr.Font = New Font("標楷體", 16 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'cacubutt1
        Me.cacubutt1.Width = Me.cacubutt1.Width * x_screen
        Me.cacubutt1.Height = Me.cacubutt1.Height * y_screen
        Me.cacubutt1.Location = New Point(39 * x_screen, 227 * y_screen)
        Me.cacubutt1.Font = New Font("標楷體", 16 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'cacubutt2
        Me.cacubutt2.Width = Me.cacubutt2.Width * x_screen
        Me.cacubutt2.Height = Me.cacubutt2.Height * y_screen
        Me.cacubutt2.Location = New Point(118 * x_screen, 227 * y_screen)
        Me.cacubutt2.Font = New Font("標楷體", 16 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'cacubutt3
        Me.cacubutt3.Width = Me.cacubutt3.Width * x_screen
        Me.cacubutt3.Height = Me.cacubutt3.Height * y_screen
        Me.cacubutt3.Location = New Point(199 * x_screen, 227 * y_screen)
        Me.cacubutt3.Font = New Font("標楷體", 16 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'cacubuttyes
        Me.cacubuttyes.Width = Me.cacubuttyes.Width * x_screen
        Me.cacubuttyes.Height = Me.cacubuttyes.Height * y_screen
        Me.cacubuttyes.Location = New Point(281 * x_screen, 227 * y_screen)
        Me.cacubuttyes.Font = New Font("標楷體", 16 * ((x_screen + y_screen) / 2), FontStyle.Regular)
    End Sub

End Class