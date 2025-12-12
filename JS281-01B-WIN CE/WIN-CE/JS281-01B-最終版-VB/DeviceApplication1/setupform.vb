Public Class setupform

    Private Sub setupform_Load(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles MyBase.Load

        Call setupformscreen()

        Me.TopMost = True
        ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        gesetlb1.Text = geset(1)
        gesetlb2.Text = geset(2)
        gesetlb3.Text = geset(3)
        gesetlb4.Text = geset(4)
        ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        Timer1.Interval = 100
        Timer1.Enabled = True
    End Sub

    Private Sub setpusbutt1_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles setpusbutt1.Click
        Dim i = pus_cnt
        caculbr = setpuslb.Text
        caculbll = pusupdatalb.Text
        caculblr = pusdowndatalb.Text
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        setpuslb.Text = caculbr
        setpus(i + 1) = caculbr
        std((i + 1) * 2 - 1) = caculbr Mod 256
        std((i + 1) * 2) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub swbutt_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles swbutt.Click
        Dim k = watt_cnt
        caculbr = swmlb.Text
        caculbll = wattupdatalb.Text
        caculblr = wattdowndatalb.Text
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        swmlb.Text = caculbr
        swm(k + 1) = caculbr
        watt((k + 1) * 2 - 1) = caculbr Mod 256
        watt((k + 1) * 2) = (caculbr \ 256) Mod 256
        wabut_f = True
    End Sub

    Private Sub gesetbutt1_Click_1(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles gesetbutt1.Click
        caculbr = gesetlb1.Text
        caculbll = 0
        caculblr = 300
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        gesetlb1.Text = caculbr
        std(55) = caculbr Mod 256
        std(56) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub gesetbutt2_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles gesetbutt2.Click
        caculbr = gesetlb2.Text
        caculbll = 0
        caculblr = 250
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        gesetlb2.Text = caculbr
        std(57) = caculbr Mod 256
        std(58) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub gesetbutt3_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles gesetbutt3.Click
        caculbr = gesetlb3.Text
        caculbll = 0
        caculblr = 250
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        gesetlb3.Text = caculbr
        std(59) = caculbr Mod 256
        std(60) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub gesetbutt4_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles gesetbutt4.Click
        caculbr = gesetlb4.Text
        caculbll = 0
        caculblr = 250
        Dim f1 As caculater
        f1 = New caculater()
        f1.ShowDialog()
        gesetlb4.Text = caculbr
        std(61) = caculbr Mod 256
        std(62) = (caculbr \ 256) Mod 256
        std_f = True
    End Sub

    Private Sub Timer1_Tick(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles Timer1.Tick
        Dim i, k As Integer
        i = pus_cnt
        pusupdata(24) = setpus(19)
        pusupdata(25) = setpus(21)
        pusupdata(26) = setpus(23)
        pusdowndata(24) = setpus(20)
        pusdowndata(25) = setpus(22)
        pusdowndata(26) = setpus(24)
        pustextlb.Text = pustext(i)
        pusupdatalb.Text = pusupdata(i)
        pusdowndatalb.Text = pusdowndata(i)
        pusinilb.Text = pusini(i)
        pusunitlb.Text = pusunit(i)
        setpuslb.Text = setpus(i + 1)
        ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        swd(1) = ((swu(1) - swm(1)) * swm(2)) \ 1024
        swd(2) = swd(1)
        swd(3) = ((swu(3) - swm(3)) * swm(4)) \ 1024
        swd(4) = swd(3)
        swd(5) = ((swu(5) - swm(5)) * swm(6)) \ 1024
        swd(6) = swd(5)
        swd(7) = ((swu(7) - swm(7)) * swm(8)) \ 1024
        swd(8) = swd(7)
        swd(9) = ((swu(9) - swm(9)) * swm(10)) \ 1024
        swd(10) = swd(9)
        swd(11) = ((swu(11) - swm(11)) * swm(12)) \ 1024
        swd(12) = swd(11)
        ';;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;;
        k = watt_cnt
        watttextlb.Text = watttext(k)
        wattupdatalb.Text = wattupdata(k)
        wattdowndatalb.Text = wattdowndata(k)
        wattinilb.Text = wattini(k)
        swulb.Text = swu(k + 1)
        swdlb.Text = swd(k + 1)
        swmlb.Text = swm(k + 1)
    End Sub

    Private Sub pusbackbut_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusbackbut.Click
        If pus_cnt = 0 Then
            pusbackbut.Visible = False
            pusnextbut.Visible = True
        Else
            pus_cnt = pus_cnt - 1
            pusnextbut.Visible = True
        End If
    End Sub

    Private Sub pusnextbut_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusnextbut.Click
        If pus_cnt = 26 Then
            pusbackbut.Visible = True
            pusnextbut.Visible = False
        Else
            pus_cnt = pus_cnt + 1
            pusbackbut.Visible = True
        End If
    End Sub

    Private Sub wattbackbut_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles wattbackbut.Click
        If watt_cnt = 0 Then
            wattbackbut.Visible = False
            wattnextbut.Visible = True
        Else
            watt_cnt = watt_cnt - 1
            wattnextbut.Visible = True
        End If
    End Sub

    Private Sub wattnextbut_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles wattnextbut.Click
        If watt_cnt = 11 Then
            wattbackbut.Visible = True
            wattnextbut.Visible = False
        Else
            watt_cnt = watt_cnt + 1
            wattbackbut.Visible = True
        End If
    End Sub

    Private Sub pusexitbut_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles pusexitbut.Click
        Me.TopMost = False
        Me.Close()
    End Sub

    Private Sub wattexitbut_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles wattexitbut.Click
        Me.TopMost = False
        Me.Close()
    End Sub

    Private Sub gesetexitbut_Click(ByVal sender As System.Object, ByVal e As System.EventArgs) Handles gesetexitbut.Click
        Me.TopMost = False
        Me.Close()
    End Sub

    Public Sub setupformscreen()
        Me.Top = 0
        Me.Left = 0

        Me.Width = Me.Width * x_screen
        Me.Height = Me.Height * y_screen

        'from---------------------------------------------------------------------------------------------------------------------
        'TabControl1
        Me.TabControl1.Width = Me.TabControl1.Width * x_screen
        Me.TabControl1.Height = Me.TabControl1.Height * y_screen
        Me.TabControl1.Location = New Point(3 * x_screen, 16 * y_screen)
        Me.TabControl1.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'pustbp1---------------------------------------------------------------------------------------------------------------------
        'pustextlb
        Me.pustextlb.Width = Me.pustextlb.Width * x_screen
        Me.pustextlb.Height = Me.pustextlb.Height * y_screen
        Me.pustextlb.Location = New Point(15 * x_screen, 13 * y_screen)
        Me.pustextlb.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'Label4
        Me.Label4.Width = Me.Label4.Width * x_screen
        Me.Label4.Height = Me.Label4.Height * y_screen
        Me.Label4.Location = New Point(15 * x_screen, 90 * y_screen)
        Me.Label4.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'pusupdatalb
        Me.pusupdatalb.Width = Me.pusupdatalb.Width * x_screen
        Me.pusupdatalb.Height = Me.pusupdatalb.Height * y_screen
        Me.pusupdatalb.Location = New Point(125 * x_screen, 90 * y_screen)
        Me.pusupdatalb.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'Label12
        Me.Label12.Width = Me.Label12.Width * x_screen
        Me.Label12.Height = Me.Label12.Height * y_screen
        Me.Label12.Location = New Point(256 * x_screen, 90 * y_screen)
        Me.Label12.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'pusdowndatalb
        Me.pusdowndatalb.Width = Me.pusdowndatalb.Width * x_screen
        Me.pusdowndatalb.Height = Me.pusdowndatalb.Height * y_screen
        Me.pusdowndatalb.Location = New Point(305 * x_screen, 90 * y_screen)
        Me.pusdowndatalb.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'Labe99
        Me.Labe99.Width = Me.Labe99.Width * x_screen
        Me.Labe99.Height = Me.Labe99.Height * y_screen
        Me.Labe99.Location = New Point(423 * x_screen, 90 * y_screen)
        Me.Labe99.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'pusinilb
        Me.pusinilb.Width = Me.pusinilb.Width * x_screen
        Me.pusinilb.Height = Me.pusinilb.Height * y_screen
        Me.pusinilb.Location = New Point(531 * x_screen, 90 * y_screen)
        Me.pusinilb.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'setpuslb
        Me.setpuslb.Width = Me.setpuslb.Width * x_screen
        Me.setpuslb.Height = Me.setpuslb.Height * y_screen
        Me.setpuslb.Location = New Point(256 * x_screen, 170 * y_screen)
        Me.setpuslb.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'pusunitlb
        Me.pusunitlb.Width = Me.pusunitlb.Width * x_screen
        Me.pusunitlb.Height = Me.pusunitlb.Height * y_screen
        Me.pusunitlb.Location = New Point(390 * x_screen, 170 * y_screen)
        Me.pusunitlb.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'setpusbutt1
        Me.setpusbutt1.Width = Me.setpusbutt1.Width * x_screen
        Me.setpusbutt1.Height = Me.setpusbutt1.Height * y_screen
        Me.setpusbutt1.Location = New Point(256 * x_screen, 213 * y_screen)
        Me.setpusbutt1.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'pusbackbut
        Me.pusbackbut.Width = Me.pusbackbut.Width * x_screen
        Me.pusbackbut.Height = Me.pusbackbut.Height * y_screen
        Me.pusbackbut.Location = New Point(200 * x_screen, 335 * y_screen)
        Me.pusbackbut.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'pusnextbut
        Me.pusnextbut.Width = Me.pusnextbut.Width * x_screen
        Me.pusnextbut.Height = Me.pusnextbut.Height * y_screen
        Me.pusnextbut.Location = New Point(340 * x_screen, 335 * y_screen)
        Me.pusnextbut.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'pusexitbut
        Me.pusexitbut.Width = Me.pusexitbut.Width * x_screen
        Me.pusexitbut.Height = Me.pusexitbut.Height * y_screen
        Me.pusexitbut.Location = New Point(520 * x_screen, 335 * y_screen)
        Me.pusexitbut.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'pustbp2---------------------------------------------------------------------------------------------------------------------
        'watttextlb
        Me.watttextlb.Width = Me.watttextlb.Width * x_screen
        Me.watttextlb.Height = Me.watttextlb.Height * y_screen
        Me.watttextlb.Location = New Point(15 * x_screen, 13 * y_screen)
        Me.watttextlb.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'Label10
        Me.Label10.Width = Me.Label10.Width * x_screen
        Me.Label10.Height = Me.Label10.Height * y_screen
        Me.Label10.Location = New Point(15 * x_screen, 90 * y_screen)
        Me.Label10.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'wattupdatalb
        Me.wattupdatalb.Width = Me.wattupdatalb.Width * x_screen
        Me.wattupdatalb.Height = Me.wattupdatalb.Height * y_screen
        Me.wattupdatalb.Location = New Point(125 * x_screen, 90 * y_screen)
        Me.wattupdatalb.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'Label14
        Me.Label14.Width = Me.Label14.Width * x_screen
        Me.Label14.Height = Me.Label14.Height * y_screen
        Me.Label14.Location = New Point(256 * x_screen, 90 * y_screen)
        Me.Label14.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'wattdowndatalb
        Me.wattdowndatalb.Width = Me.wattdowndatalb.Width * x_screen
        Me.wattdowndatalb.Height = Me.wattdowndatalb.Height * y_screen
        Me.wattdowndatalb.Location = New Point(305 * x_screen, 90 * y_screen)
        Me.wattdowndatalb.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'Label15
        Me.Label15.Width = Me.Label15.Width * x_screen
        Me.Label15.Height = Me.Label15.Height * y_screen
        Me.Label15.Location = New Point(423 * x_screen, 90 * y_screen)
        Me.Label15.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'wattinilb
        Me.wattinilb.Width = Me.wattinilb.Width * x_screen
        Me.wattinilb.Height = Me.wattinilb.Height * y_screen
        Me.wattinilb.Location = New Point(531 * x_screen, 90 * y_screen)
        Me.wattinilb.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'swulb
        Me.swulb.Width = Me.swulb.Width * x_screen
        Me.swulb.Height = Me.swulb.Height * y_screen
        Me.swulb.Location = New Point(26 * x_screen, 167 * y_screen)
        Me.swulb.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'swmlb
        Me.swmlb.Width = Me.swmlb.Width * x_screen
        Me.swmlb.Height = Me.swmlb.Height * y_screen
        Me.swmlb.Location = New Point(201 * x_screen, 167 * y_screen)
        Me.swmlb.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'swdlb
        Me.swdlb.Width = Me.swdlb.Width * x_screen
        Me.swdlb.Height = Me.swdlb.Height * y_screen
        Me.swdlb.Location = New Point(377 * x_screen, 167 * y_screen)
        Me.swdlb.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'swbutt
        Me.swbutt.Width = Me.swbutt.Width * x_screen
        Me.swbutt.Height = Me.swbutt.Height * y_screen
        Me.swbutt.Location = New Point(201 * x_screen, 216 * y_screen)
        Me.swbutt.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'wattbackbut
        Me.wattbackbut.Width = Me.wattbackbut.Width * x_screen
        Me.wattbackbut.Height = Me.wattbackbut.Height * y_screen
        Me.wattbackbut.Location = New Point(200 * x_screen, 335 * y_screen)
        Me.wattbackbut.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'wattnextbut
        Me.wattnextbut.Width = Me.wattnextbut.Width * x_screen
        Me.wattnextbut.Height = Me.wattnextbut.Height * y_screen
        Me.wattnextbut.Location = New Point(340 * x_screen, 335 * y_screen)
        Me.wattnextbut.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'wattexitbut
        Me.wattexitbut.Width = Me.wattexitbut.Width * x_screen
        Me.wattexitbut.Height = Me.wattexitbut.Height * y_screen
        Me.wattexitbut.Location = New Point(520 * x_screen, 335 * y_screen)
        Me.wattexitbut.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'pustbp3---------------------------------------------------------------------------------------------------------------------
        'Label6
        Me.Label6.Width = Me.Label6.Width * x_screen
        Me.Label6.Height = Me.Label6.Height * y_screen
        Me.Label6.Location = New Point(3 * x_screen, 10 * y_screen)
        Me.Label6.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'gesetlb1
        Me.gesetlb1.Width = Me.gesetlb1.Width * x_screen
        Me.gesetlb1.Height = Me.gesetlb1.Height * y_screen
        Me.gesetlb1.Location = New Point(55 * x_screen, 40 * y_screen)
        Me.gesetlb1.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'gesetbutt1
        Me.gesetbutt1.Width = Me.gesetbutt1.Width * x_screen
        Me.gesetbutt1.Height = Me.gesetbutt1.Height * y_screen
        Me.gesetbutt1.Location = New Point(150 * x_screen, 40 * y_screen)
        Me.gesetbutt1.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'Label7
        Me.Label7.Width = Me.Label7.Width * x_screen
        Me.Label7.Height = Me.Label7.Height * y_screen
        Me.Label7.Location = New Point(3 * x_screen, 73 * y_screen)
        Me.Label7.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'gesetlb2
        Me.gesetlb2.Width = Me.gesetlb2.Width * x_screen
        Me.gesetlb2.Height = Me.gesetlb2.Height * y_screen
        Me.gesetlb2.Location = New Point(55 * x_screen, 103 * y_screen)
        Me.gesetlb2.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'gesetbutt2
        Me.gesetbutt2.Width = Me.gesetbutt2.Width * x_screen
        Me.gesetbutt2.Height = Me.gesetbutt2.Height * y_screen
        Me.gesetbutt2.Location = New Point(150 * x_screen, 103 * y_screen)
        Me.gesetbutt2.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'Label8
        Me.Label8.Width = Me.Label8.Width * x_screen
        Me.Label8.Height = Me.Label8.Height * y_screen
        Me.Label8.Location = New Point(3 * x_screen, 136 * y_screen)
        Me.Label8.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'gesetlb3
        Me.gesetlb3.Width = Me.gesetlb3.Width * x_screen
        Me.gesetlb3.Height = Me.gesetlb3.Height * y_screen
        Me.gesetlb3.Location = New Point(55 * x_screen, 166 * y_screen)
        Me.gesetlb3.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'gesetbutt3
        Me.gesetbutt3.Width = Me.gesetbutt3.Width * x_screen
        Me.gesetbutt3.Height = Me.gesetbutt3.Height * y_screen
        Me.gesetbutt3.Location = New Point(150 * x_screen, 166 * y_screen)
        Me.gesetbutt3.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'Label9
        Me.Label9.Width = Me.Label9.Width * x_screen
        Me.Label9.Height = Me.Label9.Height * y_screen
        Me.Label9.Location = New Point(3 * x_screen, 199 * y_screen)
        Me.Label9.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'gesetlb4
        Me.gesetlb4.Width = Me.gesetlb4.Width * x_screen
        Me.gesetlb4.Height = Me.gesetlb4.Height * y_screen
        Me.gesetlb4.Location = New Point(55 * x_screen, 229 * y_screen)
        Me.gesetlb4.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'gesetbutt4
        Me.gesetbutt4.Width = Me.gesetbutt4.Width * x_screen
        Me.gesetbutt4.Height = Me.gesetbutt4.Height * y_screen
        Me.gesetbutt4.Location = New Point(150 * x_screen, 229 * y_screen)
        Me.gesetbutt4.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)

        'gesetexitbut
        Me.gesetexitbut.Width = Me.gesetexitbut.Width * x_screen
        Me.gesetexitbut.Height = Me.gesetexitbut.Height * y_screen
        Me.gesetexitbut.Location = New Point(520 * x_screen, 335 * y_screen)
        Me.gesetexitbut.Font = New Font("標楷體", 20 * ((x_screen + y_screen) / 2), FontStyle.Regular)
    End Sub
End Class