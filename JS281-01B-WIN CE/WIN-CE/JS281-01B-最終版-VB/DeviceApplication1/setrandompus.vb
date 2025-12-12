Public Class setrandompus

    Private Sub setrandompus_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load

        Call setrandompusscreen()

        Me.TopMost = True
        Timer1.Interval = 100
        Timer1.Enabled = True

        srdpbut0.Text = randompus(1)
        srdptimebut0.Text = randompus(2)
        srdpbut1.Text = randompus(3)
        srdptimebut1.Text = randompus(4)
        srdpbut2.Text = randompus(5)
        srdptimebut2.Text = randompus(6)
        srdpbut3.Text = randompus(7)
        srdptimebut3.Text = randompus(8)
        srdpbut4.Text = randompus(9)
        srdptimebut4.Text = randompus(10)
        srdpbut5.Text = randompus(11)
        srdptimebut5.Text = randompus(12)
        srdpbut6.Text = randompus(13)
        srdptimebut6.Text = randompus(14)
        srdpbut7.Text = randompus(15)
        srdptimebut7.Text = randompus(16)
        srdpbut8.Text = randompus(17)
        srdptimebut8.Text = randompus(18)
        srdpbut9.Text = randompus(19)
        srdptimebut9.Text = randompus(20)
        srdpbut10.Text = randompus(21)
        srdptimebut10.Text = randompus(22)
        srdpbut11.Text = randompus(23)
        srdptimebut11.Text = randompus(24)
        srdpbut12.Text = randompus(25)
        srdptimebut12.Text = randompus(26)
        srdpbut13.Text = randompus(27)
        srdptimebut13.Text = randompus(28)
        srdpbut14.Text = randompus(29)
        srdptimebut14.Text = randompus(30)
        srdpbut15.Text = randompus(31)
        srdptimebut15.Text = randompus(32)
        srdpbut16.Text = randompus(33)
        srdptimebut16.Text = randompus(34)
        srdpbut17.Text = randompus(35)
        srdptimebut17.Text = randompus(36)
    End Sub

    Private Sub srpbuttyes_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpbuttyes.Click
        Me.TopMost = False
        Me.Close()
    End Sub

    Private Sub srpbuttexit_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srpbuttexit.Click
        Me.TopMost = False
        Me.Close()
    End Sub

    Private Sub srdpbut0_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut0.Click
        caculbr = srdpbut0.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut0.Text = caculbr
        randompus(1) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut1.Click
        caculbr = srdpbut1.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut1.Text = caculbr
        randompus(3) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut2.Click
        caculbr = srdpbut2.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut2.Text = caculbr
        randompus(5) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut3_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut3.Click
        caculbr = srdpbut3.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut3.Text = caculbr
        randompus(7) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut4_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut4.Click
        caculbr = srdpbut4.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut4.Text = caculbr
        randompus(9) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut5_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut5.Click
        caculbr = srdpbut5.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut5.Text = caculbr
        randompus(11) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut6_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut6.Click
        caculbr = srdpbut6.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut6.Text = caculbr
        randompus(13) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut7_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut7.Click
        caculbr = srdpbut7.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut7.Text = caculbr
        randompus(15) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut8_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut8.Click
        caculbr = srdpbut8.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut8.Text = caculbr
        randompus(17) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut9_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut9.Click
        caculbr = srdpbut9.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut9.Text = caculbr
        randompus(19) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut10_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut10.Click
        caculbr = srdpbut10.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut10.Text = caculbr
        randompus(21) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut11_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut11.Click
        caculbr = srdpbut11.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut11.Text = caculbr
        randompus(23) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut12_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut12.Click
        caculbr = srdpbut12.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut12.Text = caculbr
        randompus(25) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut13_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut13.Click
        caculbr = srdpbut13.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut13.Text = caculbr
        randompus(27) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut14_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut14.Click
        caculbr = srdpbut14.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut14.Text = caculbr
        randompus(29) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut15_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut15.Click
        caculbr = srdpbut15.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut15.Text = caculbr
        randompus(31) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut16_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut16.Click
        caculbr = srdpbut16.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut16.Text = caculbr
        randompus(33) = caculbr
        srp_f = True
    End Sub

    Private Sub srdpbut17_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdpbut17.Click
        caculbr = srdpbut17.Text
        caculbll = 0
        caculblr = 6
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdpbut17.Text = caculbr
        randompus(35) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut0_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut0.Click
        caculbr = srdptimebut0.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut0.Text = caculbr
        randompus(2) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut1.Click
        caculbr = srdptimebut1.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut1.Text = caculbr
        randompus(4) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut2.Click
        caculbr = srdptimebut2.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut2.Text = caculbr
        randompus(6) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut3_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut3.Click
        caculbr = srdptimebut3.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut3.Text = caculbr
        randompus(8) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut4_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut4.Click
        caculbr = srdptimebut4.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut4.Text = caculbr
        randompus(10) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut5_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut5.Click
        caculbr = srdptimebut5.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut5.Text = caculbr
        randompus(12) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut6_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut6.Click
        caculbr = srdptimebut6.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut6.Text = caculbr
        randompus(14) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut7_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut7.Click
        caculbr = srdptimebut7.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut7.Text = caculbr
        randompus(16) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut8_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut8.Click
        caculbr = srdptimebut8.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut8.Text = caculbr
        randompus(18) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut9_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut9.Click
        caculbr = srdptimebut9.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut9.Text = caculbr
        randompus(20) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut10_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut10.Click
        caculbr = srdptimebut10.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut10.Text = caculbr
        randompus(22) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut11_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut11.Click
        caculbr = srdptimebut11.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut11.Text = caculbr
        randompus(24) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut12_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut12.Click
        caculbr = srdptimebut12.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut12.Text = caculbr
        randompus(26) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut13_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut13.Click
        caculbr = srdptimebut13.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut13.Text = caculbr
        randompus(28) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut14_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut14.Click
        caculbr = srdptimebut14.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut14.Text = caculbr
        randompus(30) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut15_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut15.Click
        caculbr = srdptimebut15.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut15.Text = caculbr
        randompus(32) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut16_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut16.Click
        caculbr = srdptimebut16.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut16.Text = caculbr
        randompus(34) = caculbr
        srp_f = True
    End Sub

    Private Sub srdptimebut17_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles srdptimebut17.Click
        caculbr = srdptimebut17.Text
        caculbll = 0
        caculblr = 99
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        srdptimebut17.Text = caculbr
        randompus(36) = caculbr
        srp_f = True
    End Sub

    Public Sub setrandompusscreen()
        Me.Top = 0
        Me.Left = 0

        Me.Width = Me.Width * x_screen
        Me.Height = Me.Height * y_screen

        'from---------------------------------------------------------------------------------------------------------------------
        'Panel1
        Me.Panel1.Width = Me.Panel1.Width * x_screen
        Me.Panel1.Height = Me.Panel1.Height * y_screen
        Me.Panel1.Location = New Point(2 * x_screen, 26 * y_screen)

        'Panel2
        Me.Panel2.Width = Me.Panel2.Width * x_screen
        Me.Panel2.Height = Me.Panel2.Height * y_screen
        Me.Panel2.Location = New Point(220 * x_screen, 26 * y_screen)

        'Panel3
        Me.Panel3.Width = Me.Panel3.Width * x_screen
        Me.Panel3.Height = Me.Panel3.Height * y_screen
        Me.Panel3.Location = New Point(435 * x_screen, 26 * y_screen)

        'srpbuttyes
        Me.srpbuttyes.Width = Me.srpbuttyes.Width * x_screen
        Me.srpbuttyes.Height = Me.srpbuttyes.Height * y_screen
        Me.srpbuttyes.Location = New Point(154 * x_screen, 422 * y_screen)
        Me.srpbuttyes.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srpbuttexit
        Me.srpbuttexit.Width = Me.srpbuttexit.Width * x_screen
        Me.srpbuttexit.Height = Me.srpbuttexit.Height * y_screen
        Me.srpbuttexit.Location = New Point(371 * x_screen, 422 * y_screen)
        Me.srpbuttexit.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'Panel1---------------------------------------------------------------------------------------------------------------------
        'srdpbut0
        Me.srdpbut0.Width = Me.srdpbut0.Width * x_screen
        Me.srdpbut0.Height = Me.srdpbut0.Height * y_screen
        Me.srdpbut0.Location = New Point(3 * x_screen, 13 * y_screen)
        Me.srdpbut0.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdpbut1
        Me.srdpbut1.Width = Me.srdpbut1.Width * x_screen
        Me.srdpbut1.Height = Me.srdpbut1.Height * y_screen
        Me.srdpbut1.Location = New Point(3 * x_screen, 78 * y_screen)
        Me.srdpbut1.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdpbut2
        Me.srdpbut2.Width = Me.srdpbut2.Width * x_screen
        Me.srdpbut2.Height = Me.srdpbut2.Height * y_screen
        Me.srdpbut2.Location = New Point(3 * x_screen, 143 * y_screen)
        Me.srdpbut2.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdpbut3
        Me.srdpbut3.Width = Me.srdpbut3.Width * x_screen
        Me.srdpbut3.Height = Me.srdpbut3.Height * y_screen
        Me.srdpbut3.Location = New Point(3 * x_screen, 208 * y_screen)
        Me.srdpbut3.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdpbut4
        Me.srdpbut4.Width = Me.srdpbut4.Width * x_screen
        Me.srdpbut4.Height = Me.srdpbut4.Height * y_screen
        Me.srdpbut4.Location = New Point(3 * x_screen, 273 * y_screen)
        Me.srdpbut4.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdpbut5
        Me.srdpbut5.Width = Me.srdpbut5.Width * x_screen
        Me.srdpbut5.Height = Me.srdpbut5.Height * y_screen
        Me.srdpbut5.Location = New Point(3 * x_screen, 338 * y_screen)
        Me.srdpbut5.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb0
        Me.srdlb0.Width = Me.srdlb0.Width * x_screen
        Me.srdlb0.Height = Me.srdlb0.Height * y_screen
        Me.srdlb0.Location = New Point(95 * x_screen, 20 * y_screen)
        Me.srdlb0.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb1
        Me.srdlb1.Width = Me.srdlb1.Width * x_screen
        Me.srdlb1.Height = Me.srdlb1.Height * y_screen
        Me.srdlb1.Location = New Point(95 * x_screen, 85 * y_screen)
        Me.srdlb1.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb2
        Me.srdlb2.Width = Me.srdlb2.Width * x_screen
        Me.srdlb2.Height = Me.srdlb2.Height * y_screen
        Me.srdlb2.Location = New Point(95 * x_screen, 150 * y_screen)
        Me.srdlb2.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb3
        Me.srdlb3.Width = Me.srdlb3.Width * x_screen
        Me.srdlb3.Height = Me.srdlb3.Height * y_screen
        Me.srdlb3.Location = New Point(95 * x_screen, 215 * y_screen)
        Me.srdlb3.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb4
        Me.srdlb4.Width = Me.srdlb4.Width * x_screen
        Me.srdlb4.Height = Me.srdlb4.Height * y_screen
        Me.srdlb4.Location = New Point(95 * x_screen, 280 * y_screen)
        Me.srdlb4.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb5
        Me.srdlb5.Width = Me.srdlb5.Width * x_screen
        Me.srdlb5.Height = Me.srdlb5.Height * y_screen
        Me.srdlb5.Location = New Point(95 * x_screen, 345 * y_screen)
        Me.srdlb5.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut0
        Me.srdptimebut0.Width = Me.srdptimebut0.Width * x_screen
        Me.srdptimebut0.Height = Me.srdptimebut0.Height * y_screen
        Me.srdptimebut0.Location = New Point(127 * x_screen, 13 * y_screen)
        Me.srdptimebut0.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut1
        Me.srdptimebut1.Width = Me.srdptimebut1.Width * x_screen
        Me.srdptimebut1.Height = Me.srdptimebut1.Height * y_screen
        Me.srdptimebut1.Location = New Point(127 * x_screen, 78 * y_screen)
        Me.srdptimebut1.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut2
        Me.srdptimebut2.Width = Me.srdptimebut2.Width * x_screen
        Me.srdptimebut2.Height = Me.srdptimebut2.Height * y_screen
        Me.srdptimebut2.Location = New Point(127 * x_screen, 143 * y_screen)
        Me.srdptimebut2.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut3
        Me.srdptimebut3.Width = Me.srdptimebut3.Width * x_screen
        Me.srdptimebut3.Height = Me.srdptimebut3.Height * y_screen
        Me.srdptimebut3.Location = New Point(127 * x_screen, 208 * y_screen)
        Me.srdptimebut3.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut4
        Me.srdptimebut4.Width = Me.srdptimebut4.Width * x_screen
        Me.srdptimebut4.Height = Me.srdptimebut4.Height * y_screen
        Me.srdptimebut4.Location = New Point(127 * x_screen, 273 * y_screen)
        Me.srdptimebut4.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut5
        Me.srdptimebut5.Width = Me.srdptimebut5.Width * x_screen
        Me.srdptimebut5.Height = Me.srdptimebut5.Height * y_screen
        Me.srdptimebut5.Location = New Point(127 * x_screen, 338 * y_screen)
        Me.srdptimebut5.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'Panel2---------------------------------------------------------------------------------------------------------------------
        'srdpbut6
        Me.srdpbut6.Width = Me.srdpbut6.Width * x_screen
        Me.srdpbut6.Height = Me.srdpbut6.Height * y_screen
        Me.srdpbut6.Location = New Point(3 * x_screen, 13 * y_screen)
        Me.srdpbut6.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdpbut7
        Me.srdpbut7.Width = Me.srdpbut7.Width * x_screen
        Me.srdpbut7.Height = Me.srdpbut7.Height * y_screen
        Me.srdpbut7.Location = New Point(3 * x_screen, 78 * y_screen)
        Me.srdpbut7.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdpbut8
        Me.srdpbut8.Width = Me.srdpbut8.Width * x_screen
        Me.srdpbut8.Height = Me.srdpbut8.Height * y_screen
        Me.srdpbut8.Location = New Point(3 * x_screen, 143 * y_screen)
        Me.srdpbut8.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdpbut9
        Me.srdpbut9.Width = Me.srdpbut9.Width * x_screen
        Me.srdpbut9.Height = Me.srdpbut9.Height * y_screen
        Me.srdpbut9.Location = New Point(3 * x_screen, 208 * y_screen)
        Me.srdpbut9.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdpbut10
        Me.srdpbut10.Width = Me.srdpbut10.Width * x_screen
        Me.srdpbut10.Height = Me.srdpbut10.Height * y_screen
        Me.srdpbut10.Location = New Point(3 * x_screen, 273 * y_screen)
        Me.srdpbut10.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdpbut11
        Me.srdpbut11.Width = Me.srdpbut11.Width * x_screen
        Me.srdpbut11.Height = Me.srdpbut11.Height * y_screen
        Me.srdpbut11.Location = New Point(3 * x_screen, 338 * y_screen)
        Me.srdpbut11.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb6
        Me.srdlb6.Width = Me.srdlb6.Width * x_screen
        Me.srdlb6.Height = Me.srdlb6.Height * y_screen
        Me.srdlb6.Location = New Point(95 * x_screen, 20 * y_screen)
        Me.srdlb6.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb7
        Me.srdlb7.Width = Me.srdlb7.Width * x_screen
        Me.srdlb7.Height = Me.srdlb7.Height * y_screen
        Me.srdlb7.Location = New Point(95 * x_screen, 85 * y_screen)
        Me.srdlb7.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb8
        Me.srdlb8.Width = Me.srdlb8.Width * x_screen
        Me.srdlb8.Height = Me.srdlb8.Height * y_screen
        Me.srdlb8.Location = New Point(95 * x_screen, 150 * y_screen)
        Me.srdlb8.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb9
        Me.srdlb9.Width = Me.srdlb9.Width * x_screen
        Me.srdlb9.Height = Me.srdlb9.Height * y_screen
        Me.srdlb9.Location = New Point(95 * x_screen, 215 * y_screen)
        Me.srdlb9.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb10
        Me.srdlb10.Width = Me.srdlb10.Width * x_screen
        Me.srdlb10.Height = Me.srdlb10.Height * y_screen
        Me.srdlb10.Location = New Point(95 * x_screen, 280 * y_screen)
        Me.srdlb10.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb11
        Me.srdlb11.Width = Me.srdlb11.Width * x_screen
        Me.srdlb11.Height = Me.srdlb11.Height * y_screen
        Me.srdlb11.Location = New Point(95 * x_screen, 345 * y_screen)
        Me.srdlb11.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut6
        Me.srdptimebut6.Width = Me.srdptimebut6.Width * x_screen
        Me.srdptimebut6.Height = Me.srdptimebut6.Height * y_screen
        Me.srdptimebut6.Location = New Point(127 * x_screen, 13 * y_screen)
        Me.srdptimebut6.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut7
        Me.srdptimebut7.Width = Me.srdptimebut7.Width * x_screen
        Me.srdptimebut7.Height = Me.srdptimebut7.Height * y_screen
        Me.srdptimebut7.Location = New Point(127 * x_screen, 78 * y_screen)
        Me.srdptimebut7.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut8
        Me.srdptimebut8.Width = Me.srdptimebut8.Width * x_screen
        Me.srdptimebut8.Height = Me.srdptimebut8.Height * y_screen
        Me.srdptimebut8.Location = New Point(127 * x_screen, 143 * y_screen)
        Me.srdptimebut8.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut9
        Me.srdptimebut9.Width = Me.srdptimebut9.Width * x_screen
        Me.srdptimebut9.Height = Me.srdptimebut9.Height * y_screen
        Me.srdptimebut9.Location = New Point(127 * x_screen, 208 * y_screen)
        Me.srdptimebut9.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut10
        Me.srdptimebut10.Width = Me.srdptimebut10.Width * x_screen
        Me.srdptimebut10.Height = Me.srdptimebut10.Height * y_screen
        Me.srdptimebut10.Location = New Point(127 * x_screen, 273 * y_screen)
        Me.srdptimebut10.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut11
        Me.srdptimebut11.Width = Me.srdptimebut11.Width * x_screen
        Me.srdptimebut11.Height = Me.srdptimebut11.Height * y_screen
        Me.srdptimebut11.Location = New Point(127 * x_screen, 338 * y_screen)
        Me.srdptimebut11.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'Panel3---------------------------------------------------------------------------------------------------------------------
        'srdpbut12
        Me.srdpbut12.Width = Me.srdpbut12.Width * x_screen
        Me.srdpbut12.Height = Me.srdpbut12.Height * y_screen
        Me.srdpbut12.Location = New Point(3 * x_screen, 13 * y_screen)
        Me.srdpbut12.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdpbut13
        Me.srdpbut13.Width = Me.srdpbut13.Width * x_screen
        Me.srdpbut13.Height = Me.srdpbut13.Height * y_screen
        Me.srdpbut13.Location = New Point(3 * x_screen, 78 * y_screen)
        Me.srdpbut13.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdpbut14
        Me.srdpbut14.Width = Me.srdpbut14.Width * x_screen
        Me.srdpbut14.Height = Me.srdpbut14.Height * y_screen
        Me.srdpbut14.Location = New Point(3 * x_screen, 143 * y_screen)
        Me.srdpbut14.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdpbut15
        Me.srdpbut15.Width = Me.srdpbut15.Width * x_screen
        Me.srdpbut15.Height = Me.srdpbut15.Height * y_screen
        Me.srdpbut15.Location = New Point(3 * x_screen, 208 * y_screen)
        Me.srdpbut15.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdpbut16
        Me.srdpbut16.Width = Me.srdpbut16.Width * x_screen
        Me.srdpbut16.Height = Me.srdpbut16.Height * y_screen
        Me.srdpbut16.Location = New Point(3 * x_screen, 273 * y_screen)
        Me.srdpbut16.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdpbut17
        Me.srdpbut17.Width = Me.srdpbut17.Width * x_screen
        Me.srdpbut17.Height = Me.srdpbut17.Height * y_screen
        Me.srdpbut17.Location = New Point(3 * x_screen, 338 * y_screen)
        Me.srdpbut17.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb12
        Me.srdlb12.Width = Me.srdlb12.Width * x_screen
        Me.srdlb12.Height = Me.srdlb12.Height * y_screen
        Me.srdlb12.Location = New Point(95 * x_screen, 20 * y_screen)
        Me.srdlb12.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb13
        Me.srdlb13.Width = Me.srdlb13.Width * x_screen
        Me.srdlb13.Height = Me.srdlb13.Height * y_screen
        Me.srdlb13.Location = New Point(95 * x_screen, 85 * y_screen)
        Me.srdlb13.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb14
        Me.srdlb14.Width = Me.srdlb14.Width * x_screen
        Me.srdlb14.Height = Me.srdlb14.Height * y_screen
        Me.srdlb14.Location = New Point(95 * x_screen, 150 * y_screen)
        Me.srdlb14.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb15
        Me.srdlb15.Width = Me.srdlb15.Width * x_screen
        Me.srdlb15.Height = Me.srdlb15.Height * y_screen
        Me.srdlb15.Location = New Point(95 * x_screen, 215 * y_screen)
        Me.srdlb15.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb16
        Me.srdlb16.Width = Me.srdlb16.Width * x_screen
        Me.srdlb16.Height = Me.srdlb16.Height * y_screen
        Me.srdlb16.Location = New Point(95 * x_screen, 280 * y_screen)
        Me.srdlb16.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdlb17
        Me.srdlb17.Width = Me.srdlb17.Width * x_screen
        Me.srdlb17.Height = Me.srdlb17.Height * y_screen
        Me.srdlb17.Location = New Point(95 * x_screen, 345 * y_screen)
        Me.srdlb17.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut12
        Me.srdptimebut12.Width = Me.srdptimebut12.Width * x_screen
        Me.srdptimebut12.Height = Me.srdptimebut12.Height * y_screen
        Me.srdptimebut12.Location = New Point(127 * x_screen, 13 * y_screen)
        Me.srdptimebut12.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut13
        Me.srdptimebut13.Width = Me.srdptimebut13.Width * x_screen
        Me.srdptimebut13.Height = Me.srdptimebut13.Height * y_screen
        Me.srdptimebut13.Location = New Point(127 * x_screen, 78 * y_screen)
        Me.srdptimebut13.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut14
        Me.srdptimebut14.Width = Me.srdptimebut14.Width * x_screen
        Me.srdptimebut14.Height = Me.srdptimebut14.Height * y_screen
        Me.srdptimebut14.Location = New Point(127 * x_screen, 143 * y_screen)
        Me.srdptimebut14.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut15
        Me.srdptimebut15.Width = Me.srdptimebut15.Width * x_screen
        Me.srdptimebut15.Height = Me.srdptimebut15.Height * y_screen
        Me.srdptimebut15.Location = New Point(127 * x_screen, 208 * y_screen)
        Me.srdptimebut15.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut16
        Me.srdptimebut16.Width = Me.srdptimebut16.Width * x_screen
        Me.srdptimebut16.Height = Me.srdptimebut16.Height * y_screen
        Me.srdptimebut16.Location = New Point(127 * x_screen, 273 * y_screen)
        Me.srdptimebut16.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'srdptimebut17
        Me.srdptimebut17.Width = Me.srdptimebut17.Width * x_screen
        Me.srdptimebut17.Height = Me.srdptimebut17.Height * y_screen
        Me.srdptimebut17.Location = New Point(127 * x_screen, 338 * y_screen)
        Me.srdptimebut17.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)
    End Sub
End Class