from sensores import Sensor


def linha_painel(sensor: Sensor) -> str:
    # So o contrato Sensor e consultado: o objeto recebido responde
    # valor(), unidade() e em_alerta() com a sua propria implementacao.
    estado = "ALERTA" if sensor.em_alerta() else "OK"
    return f"{sensor.tag}: {sensor.valor():.1f} {sensor.unidade()} | {estado}"
