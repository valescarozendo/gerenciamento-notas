class Estudante:
    QTD_NOTAS = 3
    NOTA_MINIMA = 0.0
    NOTA_MAXIMA = 10.0
    MEDIA_APROVACAO = 7.0

    def __init__(self, matricula, nome):
        matricula = str(matricula).strip()
        nome = str(nome).strip()

        if not matricula:
            raise ValueError("A matrícula não pode ser vazia.")
        if not nome:
            raise ValueError("O nome não pode ser vazio.")

        self.__matricula = matricula
        self.__nome = nome
        self.__notas = []

    @property
    def matricula(self):
        return self.__matricula

    @property
    def nome(self):
        return self.__nome

    @property
    def notas(self):
        # Retorna tupla para evitar alteração direta da lista interna
        return tuple(self.__notas)

    @property
    def notas_completas(self):
        return len(self.__notas) == self.QTD_NOTAS

    def registrar_nota(self, nota):
        if self.notas_completas:
            raise ValueError(f"{self.__nome} já possui as {self.QTD_NOTAS} notas registradas.")

        try:
            valor = float(nota)
        except (TypeError, ValueError):
            raise ValueError("A nota deve ser um número válido.")

        if not (self.NOTA_MINIMA <= valor <= self.NOTA_MAXIMA):
            raise ValueError(f"A nota deve estar entre {self.NOTA_MINIMA} e {self.NOTA_MAXIMA}.")

        self.__notas.append(valor)

    def calcular_media(self):
        if not self.notas_completas:
            return None
        return round(sum(self.__notas) / len(self.__notas), 2)

    @property
    def status(self):
        media = self.calcular_media()
        if media is None:
            return f"Pendente ({len(self.__notas)}/{self.QTD_NOTAS} notas)"
        return "Aprovado" if media >= self.MEDIA_APROVACAO else "Reprovado"

    def __str__(self):
        return f"{self.__matricula} - {self.__nome}"